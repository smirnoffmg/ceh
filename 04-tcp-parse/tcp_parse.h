#ifndef TCP_PARSE_H
#define TCP_PARSE_H

#include <stdint.h>
#include <stddef.h>

typedef struct {
    uint16_t src_port;
    uint16_t dst_port;
    uint32_t seq;
    uint32_t ack;
    uint8_t  data_offset;
    uint8_t  flag_fin;
    uint8_t  flag_syn;
    uint8_t  flag_rst;
    uint8_t  flag_psh;
    uint8_t  flag_ack;
    uint8_t  flag_urg;
    uint16_t window;
} tcp_header_t;

int tcp_parse(const uint8_t *buf, size_t len, tcp_header_t *out);

#endif
