#include "tcp_stream.h"
#include "../common/todo.h"

void tcp_stream_init(tcp_stream_t *s, uint32_t first_seq) {
    (void)s;
    (void)first_seq;
    TODO();
}

tcp_stream_status_t tcp_stream_add(tcp_stream_t *s, uint32_t seq,
                                   const uint8_t *data, size_t len) {
    (void)s;
    (void)seq;
    (void)data;
    (void)len;
    TODO();
}

size_t tcp_stream_read(tcp_stream_t *s, uint8_t *out, size_t cap) {
    (void)s;
    (void)out;
    (void)cap;
    TODO();
}
