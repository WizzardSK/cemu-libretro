#pragma once
#include <cstddef>

// Executable memory on the Switch 2 (libounce). Code is assembled in ordinary
// memory and copied in once it is finished: the running view is not writable.
namespace Switch2Jit
{
	// false when the system gives the process no executable memory
	bool Init();
	// copies the finished code in and returns where it runs, nullptr when full
	void* Publish(const void* code, size_t size);
	// everything published so far outlives ReleaseCode()
	void KeepPublished();
	// forgets the code published after KeepPublished(); none of it may run
	void ReleaseCode();
}
