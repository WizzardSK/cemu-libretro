/* Switch 2 (libounce): no mmap. Anonymous mappings come from the heap and
 * protection changes are accepted and ignored, which is enough for code that
 * maps memory to use it; code that maps memory to execute it (the recompiler)
 * needs libounce's JIT API instead (jitCreate). */
#pragma once
#include <errno.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>

#define PROT_NONE  0
#define PROT_READ  1
#define PROT_WRITE 2
#define PROT_EXEC  4
#define MAP_SHARED    0x01
#define MAP_PRIVATE   0x02
#define MAP_FIXED     0x10
#define MAP_ANONYMOUS 0x20
#define MAP_ANON      MAP_ANONYMOUS
#define MAP_NORESERVE 0x4000
#define MAP_FAILED ((void *)-1)
#define MADV_DONTNEED 4
#define MS_SYNC 4

static inline void *mmap(void *addr, size_t len, int prot, int flags, int fd, off_t off)
{
	(void)prot;
	(void)fd;
	(void)off;
	if (!(flags & MAP_ANONYMOUS) || (flags & MAP_FIXED) || addr) {
		errno = ENOSYS;
		return MAP_FAILED;
	}
	void *p = aligned_alloc(0x1000, (len + 0xfff) & ~(size_t)0xfff);
	if (!p) {
		errno = ENOMEM;
		return MAP_FAILED;
	}
	memset(p, 0, len);
	return p;
}
static inline int munmap(void *addr, size_t len) { (void)len; free(addr); return 0; }
static inline int mprotect(void *addr, size_t len, int prot) { (void)addr; (void)len; (void)prot; return 0; }
static inline int madvise(void *addr, size_t len, int advice) { (void)addr; (void)len; (void)advice; return 0; }
static inline int msync(void *addr, size_t len, int flags) { (void)addr; (void)len; (void)flags; return 0; }
