#ifndef TCP_OPTIONS_PARSE_H
#define TCP_OPTIONS_PARSE_H

#include <stdint.h>
#include <stddef.h>

#define TCP_SACK_MAX_BLOCKS 4

typedef struct {
    uint32_t left;
    uint32_t right;
} tcp_sack_block_t;

typedef struct {
    uint8_t  has_mss;
    uint16_t mss;
    uint8_t  has_window_scale;
    uint8_t  window_scale;
    uint8_t  sack_permitted;
    uint8_t  sack_block_count;
    tcp_sack_block_t sack_blocks[TCP_SACK_MAX_BLOCKS];
    uint8_t  has_timestamps;
    uint32_t ts_val;
    uint32_t ts_ecr;
} tcp_options_t;

int tcp_options_parse(const uint8_t *buf, size_t len, tcp_options_t *out);

#endif
