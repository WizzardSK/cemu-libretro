// Switch 2 (libounce): an exception nobody catches ends the process without a
// word, and RetroArch's log loses its last lines when the process dies, so the
// exception's text goes to sdmc:/retroarch/cemu-crash.txt.
#include <cstdio>
#include <cstdlib>
#include <cxxabi.h>
#include <exception>
#include <stdexcept>
#include <typeinfo>

static void cemu_switch2_step(const char* what)
{
	if (FILE* f = fopen("sdmc:/retroarch/cemu-crash.txt", "a"))
	{
		fprintf(f, "%s\n", what);
		fclose(f);
	}
}

static std::terminate_handler s_previous_terminate = nullptr;

static void switch2_terminate()
{
	// The type first: getting at the text throws the exception again, and if
	// exceptions find no way up the stack here that ends in this function too
	static bool s_again = false;
	if (s_again)
	{
		cemu_switch2_step("std::terminate: a throw inside a try block was not caught");
		abort();
	}
	s_again = true;
	if (const std::type_info* type = abi::__cxa_current_exception_type())
	{
		char line[256];
		snprintf(line, sizeof line, "std::terminate: %s", type->name());
		cemu_switch2_step(line);
	}
	const char* text = "no exception";
	if (std::exception_ptr current = std::current_exception())
	{
		try
		{
			std::rethrow_exception(current);
		}
		catch (const std::exception& e)
		{
			char line[512];
			snprintf(line, sizeof line, "std::terminate: %s", e.what());
			cemu_switch2_step(line);
			abort();
		}
		catch (...)
		{
			text = "an exception of an unknown type";
		}
	}
	char line[128];
	snprintf(line, sizeof line, "std::terminate: %s", text);
	cemu_switch2_step(line);
	abort();
}

// The handler points into the core, so it goes back before the core is closed.
extern "C" void cemu_switch2_watch_terminate(int on)
{
	if (on && !s_previous_terminate)
		s_previous_terminate = std::set_terminate(switch2_terminate);
	else if (!on && s_previous_terminate)
	{
		std::set_terminate(s_previous_terminate);
		s_previous_terminate = nullptr;
	}
}
