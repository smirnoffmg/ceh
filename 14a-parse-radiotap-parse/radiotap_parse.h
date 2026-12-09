#ifndef RADIOTAP_PARSE_H
#define RADIOTAP_PARSE_H

#include <stdint.h>
#include <stddef.h>

typedef struct {
    uint16_t length;   /* it_len: смещение до 802.11-кадра */
    uint32_t present;  /* первая маска present */
} radiotap_header_t;

int radiotap_parse(const uint8_t *buf, size_t len, radiotap_header_t *out);

#endif
