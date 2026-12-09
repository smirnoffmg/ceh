#ifndef UDP_PARSE_H
#define UDP_PARSE_H

#include <stdint.h>
#include <stddef.h>

#define UDP_HEADER_LEN 8

typedef struct {
    uint16_t src_port;
    uint16_t dst_port;
    uint16_t length;
    uint16_t checksum;
} udp_header_t;

int udp_parse(const uint8_t *buf, size_t len, udp_header_t *out);

#endif
