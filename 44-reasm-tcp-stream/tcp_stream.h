#ifndef TCP_STREAM_H
#define TCP_STREAM_H

#include <stdint.h>
#include <stddef.h>

#define TCPRS_WINDOW    16384
#define TCPRS_SEG_MAX   1460
#define TCPRS_MAX_SEGS  16
#define TCPRS_READY_MAX 16384

typedef enum {
    TCPRS_OK = 0,
    TCPRS_DROP_OLD,
    TCPRS_DROP_WINDOW,
    TCPRS_DROP_FULL,
    TCPRS_TOO_BIG,
} tcp_stream_status_t;

typedef struct {
    uint32_t seq;
    uint16_t len;
    int      used;
    uint8_t  data[TCPRS_SEG_MAX];
} tcprs_seg_t;

typedef struct {
    uint32_t    next_seq;
    uint16_t    ready_len;
    uint8_t     ready[TCPRS_READY_MAX];
    tcprs_seg_t ooo[TCPRS_MAX_SEGS];
} tcp_stream_t;

void tcp_stream_init(tcp_stream_t *s, uint32_t first_seq);
tcp_stream_status_t tcp_stream_add(tcp_stream_t *s, uint32_t seq,
                                   const uint8_t *data, size_t len);
size_t tcp_stream_read(tcp_stream_t *s, uint8_t *out, size_t cap);

#endif
