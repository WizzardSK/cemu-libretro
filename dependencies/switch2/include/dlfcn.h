/* Switch 2 (libounce): no dlopen for a core. OpenSSL's DSO code is built
 * anyway (it is only used to load engines and providers from files, which
 * the core never asks for); every call fails. */
#pragma once
#define RTLD_LAZY   0x0001
#define RTLD_NOW    0x0002
#define RTLD_GLOBAL 0x0100
#define RTLD_LOCAL  0
#define RTLD_DEFAULT ((void *)0)
static inline void *dlopen(const char *file, int mode) { (void)file; (void)mode; return 0; }
static inline void *dlsym(void *handle, const char *name) { (void)handle; (void)name; return 0; }
static inline int dlclose(void *handle) { (void)handle; return 0; }
static inline char *dlerror(void) { return (char *)"dlopen is not available"; }
typedef struct {
	const char *dli_fname;
	void *dli_fbase;
	const char *dli_sname;
	void *dli_saddr;
} Dl_info;
static inline int dladdr(const void *addr, Dl_info *info) { (void)addr; (void)info; return 0; }
