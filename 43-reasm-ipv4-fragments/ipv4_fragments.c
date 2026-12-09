#include "ipv4_fragments.h"
#include "../common/todo.h"

void reasm_init(reasm_t *r) {
    (void)r;
    TODO();
}

void reasm_expire(reasm_t *r, uint32_t now) {
    (void)r;
    (void)now;
    TODO();
}

reasm_status_t reasm_feed(reasm_t *r, const uint8_t *pkt, size_t len,
                          uint32_t now, reasm_datagram_t *out) {
    (void)r;
    (void)pkt;
    (void)len;
    (void)now;
    (void)out;
    TODO();
}
