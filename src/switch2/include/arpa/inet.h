/* Switch 2 (libounce): address text conversions, no network behind them */
#pragma once
#include <stdio.h>
#include <string.h>
#include <netinet/in.h>

#define INET_ADDRSTRLEN 16
#define INET6_ADDRSTRLEN 46

static inline int inet_pton(int af, const char *src, void *dst)
{
	unsigned a, b, c, d;
	char extra;
	if (af != AF_INET || sscanf(src, "%u.%u.%u.%u%c", &a, &b, &c, &d, &extra) != 4 || a > 255 || b > 255 || c > 255 || d > 255)
		return 0;
	uint32_t v = htonl((a << 24) | (b << 16) | (c << 8) | d);
	memcpy(dst, &v, 4);
	return 1;
}
static inline in_addr_t inet_addr(const char *cp)
{
	in_addr_t v;
	return inet_pton(AF_INET, cp, &v) == 1 ? v : INADDR_NONE;
}
static inline const char *inet_ntop(int af, const void *src, char *dst, socklen_t size)
{
	const uint8_t *p = (const uint8_t *)src;
	if (af != AF_INET || size < INET_ADDRSTRLEN)
		return 0;
	snprintf(dst, size, "%u.%u.%u.%u", p[0], p[1], p[2], p[3]);
	return dst;
}
static inline char *inet_ntoa(struct in_addr in)
{
	static char buf[INET_ADDRSTRLEN];
	inet_ntop(AF_INET, &in, buf, sizeof(buf));
	return buf;
}
