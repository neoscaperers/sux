/* crc_extern.h - Standalone IEEE 802.3 CRC32 for NetBSD mkheaders.c */
#ifndef _CRC_EXTERN_H_
#define _CRC_EXTERN_H_

#include <stddef.h>
#include <stdint.h>

static inline uint32_t crc32(uint32_t crc, const uint8_t *buf, size_t len) {
    crc = ~crc;
    while (len--) {
        crc ^= *buf++;
        for (int k = 0; k < 8; k++) {
            crc = (crc >> 1) ^ (0xedb88320U & -(crc & 1));
        }
    }
    return ~crc;
}

static inline uint32_t crc_buf(uint32_t crc, const void *buf, size_t len) {
    const uint8_t *p = (const uint8_t *)buf;
    crc = ~crc;
    while (len--) {
        crc ^= *p++;
        for (int k = 0; k < 8; k++) {
            crc = (crc >> 1) ^ (0xedb88320U & -(crc & 1));
        }
    }
    return ~crc;
}


#endif /* _CRC_EXTERN_H_ */