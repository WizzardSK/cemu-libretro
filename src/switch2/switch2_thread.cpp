// Switch 2 (libounce): the core's std::threads. Horizon keeps a thread on the
// core that created it unless told otherwise, and the default stack is too
// small for the shader compiler.
#include <switch.h>

#include <atomic>
#include <cerrno>
#include <memory>
#include <pthread.h>
#include <system_error>
#include <thread>

static void UseAllCores()
{
	u64 mask = 0;
	if (R_FAILED(svcGetInfo(&mask, InfoType_CoreMask, CUR_PROCESS_HANDLE, 0)) || !mask)
		return;
	// start them on different cores, the system may move them from there
	static std::atomic<unsigned> s_next{1};
	unsigned skip = s_next.fetch_add(1) % __builtin_popcountll(mask);
	int core = 0;
	for (u64 left = mask; left; left &= left - 1)
	{
		core = __builtin_ctzll(left);
		if (skip-- == 0)
			break;
	}
	svcSetThreadCoreMask(CUR_THREAD_HANDLE, core, static_cast<u32>(mask));
}

// In place of libstdc++'s: the core is linked with -Bsymbolic, so its own
// std::threads start here.
void std::thread::_M_start_thread(std::thread::_State_ptr state, void (*)())
{
	pthread_attr_t attr;
	pthread_attr_init(&attr);
	pthread_attr_setstacksize(&attr, 2 * 1024 * 1024);
	const int err = pthread_create(
		&_M_id._M_thread, &attr,
		[](void* param) -> void* {
			std::unique_ptr<std::thread::_State> run(static_cast<std::thread::_State*>(param));
			UseAllCores();
			run->_M_run();
			return nullptr;
		},
		state.get());
	pthread_attr_destroy(&attr);
	if (err)
		std::__throw_system_error(err);
	state.release();
}

// Horizon's pthreads have no detach (pthread_detach fails), so libstdc++'s
// throws, and the std::thread, still joinable, ends the process as the
// exception passes it. The thread runs on all the same: it is only let go of
// here. Its handle and stack stay until RetroArch ends, which is all right for
// the few that Cemu detaches.
void std::thread::detach()
{
	if (!joinable())
		std::__throw_system_error(EINVAL);
	pthread_detach(_M_id._M_thread);
	_M_id = id();
}
