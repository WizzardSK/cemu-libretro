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

	static void* TakeFromHeap(size_t size)
	{
		const size_t align = size >= kLargePage ? kLargePage : GetPageSize();
		size = (size + align - 1) & ~(align - 1);
		void* p = aligned_alloc(align, size);
		cemuLog_log(LogType::Force, "Switch 2: {} MB from the heap: {}", size >> 20, p ? fmt::format("at 0x{:x}", (uintptr_t)p) : "failed");
		return p;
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
		free(baseAddr);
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
			free(baseAddr);
	}
}
