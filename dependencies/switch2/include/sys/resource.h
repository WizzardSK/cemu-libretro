/* Switch 2 (libounce): newlib's sys/resource.h has getrusage only. Boost.Context
 * asks the stack size limit through getrlimit; there is none to report. */
#pragma once
#include_next <sys/resource.h>

#ifndef RLIM_INFINITY
typedef unsigned long rlim_t;
#define RLIM_INFINITY ((rlim_t)-1)
#define RLIMIT_STACK 3
struct rlimit {
	rlim_t rlim_cur;
	rlim_t rlim_max;
};
static inline int getrlimit(int resource, struct rlimit *rl)
{
	(void)resource;
	rl->rlim_cur = rl->rlim_max = RLIM_INFINITY;
	return 0;
}
static inline int setrlimit(int resource, const struct rlimit *rl)
{
	(void)resource; (void)rl;
	return 0;
}
#endif
