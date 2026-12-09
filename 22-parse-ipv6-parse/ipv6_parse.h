#ifndef IPV6_PARSE_H
#define IPV6_PARSE_H

#include <stdint.h>
#include <stddef.h>

#define IPV6_HEADER_LEN 40

typedef struct {
    uint8_t  version;
    uint8_t  traffic_class;
    uint32_t flow_label;
    uint16_t payload_length;
    uint8_t  next_header;
    uint8_t  hop_limit;
    uint8_t  src[16];
    uint8_t  dst[16];
} ipv6_header_t;

int ipv6_parse(const uint8_t *buf, size_t len, ipv6_header_t *out);

#endif
