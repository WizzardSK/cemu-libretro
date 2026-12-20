#include "util/MemMapper/MemMapper.h"

// Switch 2 (libounce): not done yet. The Wii U's 4 GB address space needs the
// approach of Cemu-NX2's MemMapperSwitch (base chosen so that MEM2 lands in
// the stack region, the only svcMapMemory destination); first a probe build
// measures how much room a core inside RetroArch finds there (CemuLibretro.cpp,
// switch2_log_memory_regions). Until then a reservation fails and the game
// does not start.
namespace MemMapper
{
	size_t GetPageSize() { return 0x1000; }

	void* ReserveMemory(void* baseAddr, size_t size, PAGE_PERMISSION permissionFlags)
	{
		(void)baseAddr; (void)size; (void)permissionFlags;
		return nullptr;
	}

	void FreeReservation(void* baseAddr, size_t size) { (void)baseAddr; (void)size; }

	void* AllocateMemory(void* baseAddr, size_t size, PAGE_PERMISSION permissionFlags, bool fromReservation)
	{
		(void)baseAddr; (void)size; (void)permissionFlags; (void)fromReservation;
		return nullptr;
	}

	void FreeMemory(void* baseAddr, size_t size, bool fromReservation) { (void)baseAddr; (void)size; (void)fromReservation; }
}
