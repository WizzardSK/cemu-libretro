/* Switch 2 (libounce): no sockets. The types and constants, and functions
 * that fail with ENETDOWN, so that Cemu's network code (nsysnet, the GDB stub,
 * the online services) builds and finds itself offline. */
#pragma once
#include <errno.h>
#include <stddef.h>
#include <stdint.h>
#include <sys/types.h>

typedef uint32_t socklen_t;
typedef uint16_t sa_family_t;

struct sockaddr {
	sa_family_t sa_family;
	char sa_data[14];
};
struct sockaddr_storage {
	sa_family_t ss_family;
	char __ss_pad[126];
};
struct linger {
	int l_onoff;
	int l_linger;
};

#define AF_UNSPEC 0
#define AF_UNIX   1
#define AF_INET   2
#define AF_INET6  10
#define PF_UNSPEC AF_UNSPEC
#define PF_INET   AF_INET
#define PF_INET6  AF_INET6
#define SOCK_STREAM 1
#define SOCK_DGRAM  2
#define SOCK_RAW    3
#define SOL_SOCKET   0xffff
#define SO_DEBUG     0x0001
#define SO_ACCEPTCONN 0x0002
#define SO_REUSEADDR 0x0004
#define SO_KEEPALIVE 0x0008
#define SO_DONTROUTE 0x0010
#define SO_BROADCAST 0x0020
#define SO_LINGER    0x0080
#define SO_OOBINLINE 0x0100
#define SO_REUSEPORT 0x0200
#define SO_SNDBUF    0x1001
#define SO_RCVBUF    0x1002
#define SO_SNDLOWAT  0x1003
#define SO_RCVLOWAT  0x1004
#define SO_SNDTIMEO  0x1005
#define SO_RCVTIMEO  0x1006
#define SO_ERROR     0x1007
#define SO_TYPE      0x1008
#define MSG_OOB      0x01
#define MSG_PEEK     0x02
#define MSG_DONTROUTE 0x04
#define MSG_WAITALL  0x40
#define MSG_DONTWAIT 0x80
#define MSG_NOSIGNAL 0x4000
#define SHUT_RD   0
#define SHUT_WR   1
#define SHUT_RDWR 2
#define SOMAXCONN 128

#ifdef __cplusplus
extern "C" {
#endif
static inline int cemu_switch2_nonet(void) { errno = ENETDOWN; return -1; }
static inline int socket(int d, int t, int p) { (void)d; (void)t; (void)p; return cemu_switch2_nonet(); }
static inline int bind(int s, const struct sockaddr *a, socklen_t l) { (void)s; (void)a; (void)l; return cemu_switch2_nonet(); }
static inline int connect(int s, const struct sockaddr *a, socklen_t l) { (void)s; (void)a; (void)l; return cemu_switch2_nonet(); }
static inline int listen(int s, int b) { (void)s; (void)b; return cemu_switch2_nonet(); }
static inline int accept(int s, struct sockaddr *a, socklen_t *l) { (void)s; (void)a; (void)l; return cemu_switch2_nonet(); }
static inline ssize_t send(int s, const void *b, size_t n, int f) { (void)s; (void)b; (void)n; (void)f; return cemu_switch2_nonet(); }
static inline ssize_t recv(int s, void *b, size_t n, int f) { (void)s; (void)b; (void)n; (void)f; return cemu_switch2_nonet(); }
static inline ssize_t sendto(int s, const void *b, size_t n, int f, const struct sockaddr *a, socklen_t l) { (void)s; (void)b; (void)n; (void)f; (void)a; (void)l; return cemu_switch2_nonet(); }
static inline ssize_t recvfrom(int s, void *b, size_t n, int f, struct sockaddr *a, socklen_t *l) { (void)s; (void)b; (void)n; (void)f; (void)a; (void)l; return cemu_switch2_nonet(); }
static inline int setsockopt(int s, int lv, int o, const void *v, socklen_t l) { (void)s; (void)lv; (void)o; (void)v; (void)l; return cemu_switch2_nonet(); }
static inline int getsockopt(int s, int lv, int o, void *v, socklen_t *l) { (void)s; (void)lv; (void)o; (void)v; (void)l; return cemu_switch2_nonet(); }
static inline int shutdown(int s, int h) { (void)s; (void)h; return cemu_switch2_nonet(); }
static inline int getsockname(int s, struct sockaddr *a, socklen_t *l) { (void)s; (void)a; (void)l; return cemu_switch2_nonet(); }
static inline int getpeername(int s, struct sockaddr *a, socklen_t *l) { (void)s; (void)a; (void)l; return cemu_switch2_nonet(); }
#ifdef __cplusplus
}
#endif
