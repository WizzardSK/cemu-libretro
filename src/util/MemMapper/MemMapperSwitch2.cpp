#include "util/MemMapper/MemMapper.h"
#include "Cemu/Logging/CemuLogging.h"

#include <cstdlib>
#include <cstring>
#include <mutex>

// Switch 2 (libounce): a homebrew process cannot reserve addresses and back
// them later. svcMapMemory only reaches the stack region, where RetroArch
// leaves no gigabyte in one piece, and svcMapPhysicalMemory has nothing left,
// as RetroArch's heap holds nearly all of the process's memory. That heap has
// the room though, so a reservation is a block of it, backed from the start -
// the Wii U's 4 GB address space too, as in Cemu-NX2.
namespace MemMapper
{
	// the Wii U's address space starts on a large page
	static constexpr size_t kLargePage = 0x200000;

	size_t GetPageSize() { return 0x1000; }

	// newlib's malloc refuses anything over INT_MAX, however much room there
	// is, so a larger block is made of pieces that malloc took one after the
	// other from the end of its heap. What malloc keeps between two pieces is
	// put aside while the block is in use, and put back before they are freed.
	// One such block at a time: the Wii U's address space.
	static constexpr size_t kMallocMax = 0x7F000000;
	static constexpr size_t kMaxPieces = 4;
	static constexpr size_t kMaxGap = 64;

	struct LargeBlock
	{
		void* base;
		size_t count;
		uint8_t* pieces[kMaxPieces];
		size_t gap[kMaxPieces];
		uint8_t between[kMaxPieces][kMaxGap];
	};
	static std::mutex s_largeMutex;
	static LargeBlock s_large{};

	static void FreePieces(LargeBlock& block)
	{
		for (size_t i = 0; i < block.count; i++)
			free(block.pieces[i]);
		block = {};
	}

	// size and align are multiples of the page size
	static void* TakeLarge(size_t size, size_t align)
	{
		std::lock_guard lock(s_largeMutex);
		if (s_large.base)
			return nullptr;
		const size_t count = (size + align + kMallocMax - 1) / kMallocMax;
		if (count > kMaxPieces)
			return nullptr;
		const size_t pieceSize = ((size + align) / count + GetPageSize()) & ~(GetPageSize() - 1);
		// The pieces that did not follow each other are held until there are
		// some that do: freed at once, malloc would only give them again
		LargeBlock failed[4]{};
		void* base = nullptr;
		for (LargeBlock& attempt : failed)
		{
			LargeBlock block{};
			bool inARow = true;
			while (block.count < count)
			{
				uint8_t* const piece = static_cast<uint8_t*>(malloc(pieceSize));
				if (!piece)
					break;
				const size_t i = block.count++;
				block.pieces[i] = piece;
				if (i == 0)
					continue;
				uint8_t* const end = block.pieces[i - 1] + pieceSize;
				if (piece < end || piece > end + kMaxGap)
				{
					inARow = false;
					break;
				}
				block.gap[i] = piece - end;
			}
			cemuLog_log(LogType::Force, "Switch 2: {} of {} pieces of {} MB from 0x{:x}, {}", block.count, count, pieceSize >> 20,
				(uintptr_t)block.pieces[0], inARow ? "in a row" : "apart");
			if (inARow && block.count == count)
			{
				for (size_t i = 1; i < count; i++)
					memcpy(block.between[i], block.pieces[i] - block.gap[i], block.gap[i]);
				base = block.base = (void*)(((uintptr_t)block.pieces[0] + align - 1) & ~(uintptr_t)(align - 1));
				s_large = block;
				break;
			}
			attempt = block;
			if (inARow)
				break; // no room for the rest
		}
		for (LargeBlock& block : failed)
			FreePieces(block);
		return base;
	}

	static bool FreeLarge(void* base)
	{
		std::lock_guard lock(s_largeMutex);
		if (!base || base != s_large.base)
			return false;
		for (size_t i = 1; i < s_large.count; i++)
			memcpy(s_large.pieces[i] - s_large.gap[i], s_large.between[i], s_large.gap[i]);
		FreePieces(s_large);
		return true;
	}

	static void* TakeFromHeap(size_t size)
	{
		const size_t align = size >= kLargePage ? kLargePage : GetPageSize();
		size = (size + align - 1) & ~(align - 1);
		void* p = size + align > kMallocMax ? TakeLarge(size, align) : aligned_alloc(align, size);
		cemuLog_log(LogType::Force, "Switch 2: {} MB from the heap: {}", size >> 20, p ? fmt::format("at 0x{:x}", (uintptr_t)p) : "failed");
		return p;
	}

	static void GiveToHeap(void* p)
	{
		if (!FreeLarge(p))
			free(p);
	}

	void* ReserveMemory(void* baseAddr, size_t size, PAGE_PERMISSION permissionFlags)
	{
		(void)permissionFlags;
		if (baseAddr)
			return nullptr;
		return TakeFromHeap(size);
	}

	void FreeReservation(void* baseAddr, size_t size)
	{
		(void)size;
		GiveToHeap(baseAddr);
	}

	// Fresh memory reads as zero, and so does what is allocated again after
	// FreeMemory()
	void* AllocateMemory(void* baseAddr, size_t size, PAGE_PERMISSION permissionFlags, bool fromReservation)
	{
		(void)permissionFlags;
		if (!fromReservation)
			baseAddr = baseAddr ? nullptr : TakeFromHeap(size);
		if (baseAddr)
			memset(baseAddr, 0, size);
		return baseAddr;
	}

	void FreeMemory(void* baseAddr, size_t size, bool fromReservation)
	{
		(void)size;
		if (!fromReservation)
			GiveToHeap(baseAddr);
	}
}
