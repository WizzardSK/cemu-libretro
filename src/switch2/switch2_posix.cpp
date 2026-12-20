// Switch 2 (libounce): POSIX functions newlib declares and libounce does not
// provide. A homebrew process has one user and no signals.
#include <errno.h>
#include <signal.h>
#include <unistd.h>

extern "C" {
uid_t getuid(void) { return 0; }
uid_t geteuid(void) { return 0; }
gid_t getgid(void) { return 0; }
gid_t getegid(void) { return 0; }

int sigaction(int sig, const struct sigaction *act, struct sigaction *old)
{
	(void)sig; (void)act; (void)old;
	errno = ENOSYS;
	return -1;
}

long sysconf(int name)
{
	switch (name)
	{
#ifdef _SC_PAGESIZE
	case _SC_PAGESIZE: return 0x1000;
#endif
#ifdef _SC_NPROCESSORS_ONLN
	case _SC_NPROCESSORS_ONLN: return 6; // the cores an application gets
#endif
#ifdef _SC_NPROCESSORS_CONF
	case _SC_NPROCESSORS_CONF: return 6;
#endif
	default: errno = EINVAL; return -1;
	}
}
}
