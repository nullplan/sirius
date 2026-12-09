#ifndef __ARPA_INET_H
#define __ARPA_INET_H

#include <stdint.h>
#include <sirius/types/in_port_t.h>
#include <sirius/types/struct_in_addr.h>
#include <sirius/types/socklen_t.h>
#include <sirius/features.h>
#include <bits/endian.h>

#ifdef __cplusplus
extern "C" {
#endif
#define INET_ADDRSTRLEN 16
#define INET6_ADDRSTRLEN 46

uint32_t htonl(uint32_t);
uint16_t htons(uint16_t);
uint32_t ntohl(uint32_t);
uint16_t ntohs(uint16_t);

#if __STDC_ENDIAN_NATIVE__ == 1234
static inline uint16_t __inet_bswap16(uint16_t __x)
{
    return __x >> 8 | __x << 8;
}
static inline uint32_t __inet_bswap32(uint32_t __x)
{
    return __x >> 24 | (__x >> 8) & 0xff00 | (__x & 0xff00) << 8 | __x << 24;
}
#define htonl(x) __inet_bswap32(x)
#define ntohl(x) __inet_bswap32(x)
#define htons(x) __inet_bswap16(x)
#define ntohs(x) __inet_bswap16(x)
#else
#define htonl(x) ((uint32_t)((x) * 1))
#define ntohl(x) ((uint32_t)((x) * 1))
#define htons(x) ((uint16_t)((x) * 1))
#define ntohs(x) ((uint16_t)((x) * 1))
#endif

in_addr_t inet_addr(const char *);
char *inet_ntoa(struct in_addr);
const char *inet_ntop(int, const void *__restrict, char *__restrict, socklen_t);
int inet_pton(int, const char *__restrict, void *__restrict);

#ifdef __cplusplus
}
#endif
#endif
