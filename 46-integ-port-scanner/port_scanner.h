#ifndef PORT_SCANNER_H
#define PORT_SCANNER_H

#include <stdint.h>
#include <stddef.h>

typedef enum {
    PORT_UNKNOWN = 0,
    PORT_OPEN,
    PORT_CLOSED,
} port_state_t;

typedef struct {
    uint16_t src_port;
    uint16_t dst_port;
    uint32_t seq;
} probe_t;

typedef struct {
    int per_second;
    long window_start;
    int sent_in_window;
} rate_limiter_t;

typedef struct {
    uint8_t src_ip[4];
    uint8_t dst_ip[4];
    uint16_t src_port;
    uint32_t seq;
    rate_limiter_t limiter;
} scanner_t;

typedef int (*send_fn)(const uint8_t *frame, size_t len, void *ctx);

int ports_parse(const char *spec, uint16_t *out, size_t cap);

size_t tcp_syn_probe_build(uint8_t *out, size_t cap, const uint8_t src_ip[4],
                           const uint8_t dst_ip[4], const probe_t *p);

port_state_t classify_reply(const uint8_t *seg, size_t len, const probe_t *p);

void rate_limiter_init(rate_limiter_t *r, int per_second);
int rate_limit_allow(rate_limiter_t *r, long now);

long scan_send_from(scanner_t *s, const uint16_t *ports, size_t n, size_t from,
                    long now, send_fn send, void *ctx);

#endif
