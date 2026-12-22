// Switch 2 (libounce) diagnostics: RetroArch's log and Cemu's lose their last
// lines when the process dies, so what the core logs goes to
// sdmc:/retroarch/cemu-steps.txt too, closed after every line. A new file for
// every start of RetroArch; the one before it is kept as cemu-steps-prev.txt.
#include <cstdio>
#include <cstdlib>
#include <cxxabi.h>
#include <cstring>
#include <exception>
#include <mutex>
#include <stdexcept>
#include <typeinfo>

extern "C" void cemu_switch2_step(const char* what)
{
	// one line per key in keys.txt: thousands of writes to the SD card
	if (strncmp(what, "[KeyCache] Invalid", 18) == 0 || strncmp(what, "[KeyCache] Read line", 20) == 0)
		return;
	static std::mutex s_mutex;
	static bool s_started = false;
	std::lock_guard lock(s_mutex);
	if (!s_started)
	{
		remove("sdmc:/retroarch/cemu-steps-prev.txt");
		rename("sdmc:/retroarch/cemu-steps.txt", "sdmc:/retroarch/cemu-steps-prev.txt");
	}
	FILE* f = fopen("sdmc:/retroarch/cemu-steps.txt", s_started ? "a" : "w");
	if (!f)
		return;
	s_started = true;
	fprintf(f, "%s\n", what);
	fclose(f);
}

// An exception nobody catches ends the process without a word; its text goes
// to the steps file first.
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

// Whether a throw reaches its catch in the core at all
extern "C" void cemu_switch2_test_exceptions(void)
{
	cemu_switch2_step("exceptions: throwing one");
	try
	{
		throw std::runtime_error("a test");
	}
	catch (const std::exception&)
	{
		cemu_switch2_step("exceptions: caught, they work");
	}
}
