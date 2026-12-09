#ifndef __ENDIAN_H
#define __ENDIAN_H

#define LITTLE_ENDIAN 1234
#define BIG_ENDIAN 4321
#include <bits/endian.h>
#define BYTE_ORDER __STDC_ENDIAN_NATIVE__

#include <stdint.h>

uint16_t be16toh(uint16_t);
uint32_t be32toh(uint32_t);
uint64_t be64toh(uint64_t);
uint16_t le16toh(uint16_t);
uint32_t le32toh(uint32_t);
uint64_t le64toh(uint64_t);
uint16_t htobe16(uint16_t);
uint32_t htobe32(uint32_t);
uint64_t htobe64(uint64_t);
uint16_t htole16(uint16_t);
uint32_t htole32(uint32_t);
uint64_t htole64(uint64_t);

static inline uint16_t __end_bswap16(uint16_t __x) {
    return __x >> 8 | __x << 8;
}

static inline uint32_t __end_bswap32(uint32_t __x) {
    return __x >> 24 | (__x >> 8) & 0xff00 | (__x & 0xff00) << 8 | __x << 24;
}

static inline uint64_t __end_bswap64(uint64_t __x) {
    return __end_bswap32(__x >> 32) | (__end_bswap32(__x) + 0ull) << 32;
}
#if BYTE_ORDER == LITTLE_ENDIAN
#define le16toh(x) ((uint16_t)((x) * 1))
#define le32toh(x) ((uint32_t)((x) * 1))
#define le64toh(x) ((uint64_t)((x) * 1))
#define htole16(x) ((uint16_t)((x) * 1))
#define htole32(x) ((uint32_t)((x) * 1))
#define htole64(x) ((uint64_t)((x) * 1))
#define be16toh(x) __end_bswap16(x)
#define be32toh(x) __end_bswap32(x)
#define be64toh(x) __end_bswap64(x)
#define tohbe16(x) __end_bswap16(x)
#define tohbe32(x) __end_bswap32(x)
#define tohbe64(x) __end_bswap64(x)
#else
#define be16toh(x) ((uint16_t)((x) * 1))
#define be32toh(x) ((uint32_t)((x) * 1))
#define be64toh(x) ((uint64_t)((x) * 1))
#define htobe16(x) ((uint16_t)((x) * 1))
#define htobe32(x) ((uint32_t)((x) * 1))
#define htobe64(x) ((uint64_t)((x) * 1))
#define le16toh(x) __end_bswap16(x)
#define le32toh(x) __end_bswap32(x)
#define le64toh(x) __end_bswap64(x)
#define tohle16(x) __end_bswap16(x)
#define tohle32(x) __end_bswap32(x)
#define tohle64(x) __end_bswap64(x)
#endif

#endif
