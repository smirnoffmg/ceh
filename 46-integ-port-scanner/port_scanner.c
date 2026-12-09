#include "port_scanner.h"
#include "../common/todo.h"

int ports_parse(const char *spec, uint16_t *out, size_t cap) {
    (void)spec;
    (void)out;
    (void)cap;
    TODO();
}

size_t tcp_syn_probe_build(uint8_t *out, size_t cap, const uint8_t src_ip[4],
                           const uint8_t dst_ip[4], const probe_t *p) {
    (void)out;
    (void)cap;
    (void)src_ip;
    (void)dst_ip;
    (void)p;
    TODO();
}

port_state_t classify_reply(const uint8_t *seg, size_t len, const probe_t *p) {
    (void)seg;
    (void)len;
    (void)p;
    TODO();
}

void rate_limiter_init(rate_limiter_t *r, int per_second) {
    (void)r;
    (void)per_second;
    TODO();
}

int rate_limit_allow(rate_limiter_t *r, long now) {
    (void)r;
    (void)now;
    TODO();
}

long scan_send_from(scanner_t *s, const uint16_t *ports, size_t n, size_t from,
                    long now, send_fn send, void *ctx) {
    (void)s;
    (void)ports;
    (void)n;
    (void)from;
    (void)now;
    (void)send;
    (void)ctx;
    TODO();
}
