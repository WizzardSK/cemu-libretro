// Switch 2 (libounce) diagnostics: RetroArch crashed loading the core before
// the core logged anything. Breadcrumbs to sdmc:/retroarch/cemu-steps.txt,
// the first from a constructor that runs before every other one of the core's
// (init_priority 101), the next from the core's entry points, so the file says
// whether the loader, a static initializer or retro_* went down.
#include <cstdio>

extern "C" void cemu_switch2_step(const char* what)
{
	FILE* f = fopen("sdmc:/retroarch/cemu-steps.txt", "a");
	if (!f)
		return;
	fprintf(f, "%s\n", what);
	fclose(f);
}

namespace
{
	struct FirstStep
	{
		FirstStep() { cemu_switch2_step("constructors: first"); }
	};
	__attribute__((init_priority(101))) FirstStep s_firstStep;

	struct LastStep
	{
		LastStep() { cemu_switch2_step("constructors: last (default priority, this file's turn)"); }
	};
	LastStep s_lastStep;
}
