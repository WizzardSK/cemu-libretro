#include "util/MemMapper/MemMapper.h"
#include "Cemu/Logging/CemuLogging.h"

#include <cstdlib>
#include <cstring>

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

	// malloc is libounce's mimalloc: one arena over most of the heap, where a
	// block can be as large as the room there is, and a small pool (at most
	// 128 MB) that every block aligned beyond 64 KB comes from. So a large
	// block is asked for with room to align it here, and what malloc returned
	// is kept in front of it.
	static void* TakeFromHeap(size_t size)
	{
		void* p = nullptr;
		if (size >= kLargePage)
		{
			void* const block = malloc(size + kLargePage + sizeof(void*));
			if (block)
			{
				p = (void*)(((uintptr_t)block + sizeof(void*) + kLargePage - 1) & ~(uintptr_t)(kLargePage - 1));
				((void**)p)[-1] = block;
			}
		}
		else
		{
			// (the page in front holds the pointer)
			size = (size + GetPageSize() - 1) & ~(GetPageSize() - 1);
			uint8_t* const block = static_cast<uint8_t*>(aligned_alloc(GetPageSize(), size + GetPageSize()));
			if (block)
			{
				p = block + GetPageSize();
				((void**)p)[-1] = block;
			}
		}
		cemuLog_log(LogType::Force, "Switch 2: {} MB from the heap: {}", size >> 20, p ? fmt::format("at 0x{:x}", (uintptr_t)p) : "failed");
		return p;
	}

	static void GiveToHeap(void* p)
	{
		if (p)
			free(((void**)p)[-1]);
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
