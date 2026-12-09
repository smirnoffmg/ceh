#ifndef ICMPV6_ND_PARSE_H
#define ICMPV6_ND_PARSE_H

#include <stdint.h>
#include <stddef.h>

#define ICMPV6_ND_MIN_LEN 24

typedef struct {
    uint8_t type;
    uint8_t code;
    uint16_t checksum;
    uint8_t router;
    uint8_t solicited;
    uint8_t override_flag;
    uint8_t target[16];
    uint8_t has_ll_addr;
    uint8_t ll_addr[6];
} icmpv6_nd_t;

int icmpv6_nd_parse(const uint8_t *buf, size_t len, icmpv6_nd_t *out);

#endif
