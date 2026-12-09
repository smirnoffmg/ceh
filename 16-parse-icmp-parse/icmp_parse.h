#ifndef ICMP_PARSE_H
#define ICMP_PARSE_H

#include <stdint.h>
#include <stddef.h>

#define ICMP_HEADER_LEN 8

typedef struct {
    uint8_t  type;
    uint8_t  code;
    uint16_t checksum;
    uint16_t id;   /* для echo; для других типов — сырые байты rest of header */
    uint16_t seq;  /* для echo; для других типов — сырые байты rest of header */
} icmp_header_t;

int icmp_parse(const uint8_t *buf, size_t len, icmp_header_t *out);

#endif
