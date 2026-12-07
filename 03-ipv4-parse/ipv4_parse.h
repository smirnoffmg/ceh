#ifndef IPV4_PARSE_H
#define IPV4_PARSE_H

#include <stdint.h>
#include <stddef.h>

#define IPV4_PROTO_ICMP 1
#define IPV4_PROTO_TCP  6
#define IPV4_PROTO_UDP  17

typedef struct {
    uint8_t  ihl;
    uint8_t  protocol;
    uint8_t  ttl;
    uint16_t total_length;
    uint16_t checksum;
    uint8_t  src_ip[4];
    uint8_t  dst_ip[4];
} ipv4_header_t;

int ipv4_parse(const uint8_t *buf, size_t len, ipv4_header_t *out);
int ipv4_checksum_valid(const uint8_t *buf, size_t len);

#endif
