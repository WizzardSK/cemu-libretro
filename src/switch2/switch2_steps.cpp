// Switch 2 (libounce) diagnostics: RetroArch's log and Cemu's lose their last
// lines when the process dies, so what the core logs goes to
// sdmc:/retroarch/cemu-steps.txt too, closed after every line. A new file for
// every start of RetroArch.
#include <cstdio>
#include <mutex>

extern "C" void cemu_switch2_step(const char* what)
{
	static std::mutex s_mutex;
	static bool s_started = false;
	std::lock_guard lock(s_mutex);
	FILE* f = fopen("sdmc:/retroarch/cemu-steps.txt", s_started ? "a" : "w");
	if (!f)
		return;
	s_started = true;
	fprintf(f, "%s\n", what);
	fclose(f);
}
