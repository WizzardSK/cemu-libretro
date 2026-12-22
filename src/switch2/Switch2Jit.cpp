#include <switch.h>
#include <kaihen.h>

#include <algorithm>
#include <cstring>
#include <mutex>

#include "Switch2Jit.h"
#include "Cemu/Logging/CemuLogging.h"

namespace
{
	// A block at a time, the next one when a game's code has filled the last
	constexpr size_t kArenaSize = 32 * 1024 * 1024;
	constexpr size_t kMaxArenas = 8;

	struct Arena
	{
		Jit jit;
		size_t used;
		size_t keep;
	};

	struct Arenas
	{
		Arena list[kMaxArenas]{};
		size_t count = 0;
		std::mutex mutex;

		bool Add()
		{
			if (count == kMaxArenas)
				return false;
			Arena& arena = list[count];
			arena = {};
			Result rc = jitCreate(&arena.jit, kArenaSize);
			// Code is added while the rest of it runs, so the writable view has
			// to be apart from the running one
			if (R_SUCCEEDED(rc) && arena.jit.type != JitType_CodeMemory && arena.jit.rw_addr == arena.jit.src_addr)
			{
				jitClose(&arena.jit);
				rc = MAKERESULT(Module_Libnx, LibnxError_JitUnavailable);
			}
			cemuLog_log(LogType::Force, "Switch 2: {} MB of executable memory, result 0x{:08x}", kArenaSize >> 20, (uint32_t)rc);
			if (R_FAILED(rc))
				return false;
			count++;
			return true;
		}

		~Arenas()
		{
			for (size_t i = 0; i < count; i++)
				jitClose(&list[i].jit);
		}
	} s_arenas;
}

bool Switch2Jit::Init()
{
	std::lock_guard lock(s_arenas.mutex);
	return s_arenas.count || s_arenas.Add();
}

void* Switch2Jit::Publish(const void* code, size_t size)
{
	std::lock_guard lock(s_arenas.mutex);
	const size_t room = (size + 15) & ~(size_t)15;
	if (!size || room > kArenaSize)
		return nullptr;
	Arena* arena = std::find_if(s_arenas.list, s_arenas.list + s_arenas.count, [&](const Arena& a) { return kArenaSize - a.used >= room; });
	if (arena == s_arenas.list + s_arenas.count && !s_arenas.Add())
		return nullptr;

	const size_t offset = arena->used;
	uint8_t* const writable = static_cast<uint8_t*>(arena->jit.rw_addr) + offset;
	uint8_t* const running = static_cast<uint8_t*>(arena->jit.rx_addr) + offset;
	memcpy(writable, code, size);
	if (arena->jit.type == JitType_CodeMemory)
	{
		armDCacheFlush(writable, size);
	}
	else if (const Result rc = kaihenPublishJitAlias(&arena->jit, offset, writable, size); R_FAILED(rc))
	{
		cemuLog_log(LogType::Force, "Switch 2: publishing {} bytes of code failed: 0x{:08x}", size, (uint32_t)rc);
		return nullptr;
	}
	armICacheInvalidate(running, size);
	arena->used += room;
	return running;
}

void Switch2Jit::KeepPublished()
{
	std::lock_guard lock(s_arenas.mutex);
	for (size_t i = 0; i < s_arenas.count; i++)
		s_arenas.list[i].keep = s_arenas.list[i].used;
}

void Switch2Jit::ReleaseCode()
{
	std::lock_guard lock(s_arenas.mutex);
	for (size_t i = 0; i < s_arenas.count; i++)
		s_arenas.list[i].used = s_arenas.list[i].keep;
}
