/* Switch 2 (libounce): what newlib and libounce lack that Cemu reaches for,
 * included ahead of every source file of the core (see CMakeLists.txt). */
#pragma once
#ifdef __SWITCH2__
#include <errno.h>
#include <stdlib.h>
#include <strings.h>
#include <time.h>
#include <pthread.h>

#define _strcmpi strcasecmp
#define _putenv(s) putenv((char *)(s))

#ifndef CLOCK_MONOTONIC_RAW
#define CLOCK_MONOTONIC_RAW CLOCK_MONOTONIC
#endif
#ifndef ESHUTDOWN
#define ESHUTDOWN 108
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* diagnostics breadcrumbs (src/switch2/switch2_steps.cpp) */
void cemu_switch2_step(const char *what);

#ifdef __cplusplus
}
/* Diagnostics: RetroArch crashed in one of the core's static initializers.
 * Every C++ source of the core says when its static initialization starts:
 * this object comes before every other one of its file. The last name in
 * sdmc:/retroarch/cemu-steps.txt is the file whose initializers crashed. */
namespace
{
	struct CemuSwitch2FileStep
	{
		CemuSwitch2FileStep() { cemu_switch2_step(__BASE_FILE__); }
	};
	CemuSwitch2FileStep cemu_switch2_file_step;
}
extern "C" {
#endif

/* newlib declares it only for some feature-test macros */
static inline int cemu_switch2_posix_memalign(void **out, size_t align, size_t size)
{
	void *p = aligned_alloc(align, (size + align - 1) / align * align);
	if (!p)
		return ENOMEM;
	*out = p;
	return 0;
}
#define posix_memalign cemu_switch2_posix_memalign

/* Horizon threads have no name the core could set */
static inline int pthread_setname_np(pthread_t thread, const char *name)
{
	(void)thread;
	(void)name;
	return 0;
}

/* newlib has mktime only; this is its UTC counterpart */
static inline time_t cemu_switch2_timegm(struct tm *tm)
{
	long long y = tm->tm_year + 1900LL, m = tm->tm_mon + 1;
	if (m <= 2) {
		y--;
		m += 12;
	}
	long long days = 365 * y + y / 4 - y / 100 + y / 400 + (153 * (m - 3) + 2) / 5 + tm->tm_mday - 719469;
	return (time_t)(days * 86400 + tm->tm_hour * 3600 + tm->tm_min * 60 + tm->tm_sec);
}
#define timegm cemu_switch2_timegm

#ifdef __cplusplus
}
#endif
#endif
