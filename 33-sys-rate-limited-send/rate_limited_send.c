#include "rate_limited_send.h"
#include "../common/todo.h"

void token_bucket_init(token_bucket_t *tb, uint32_t rate_pps, uint32_t burst, uint64_t now_us) {
    (void)tb;
    (void)rate_pps;
    (void)burst;
    (void)now_us;
    TODO();
}

int rate_send(token_bucket_t *tb, uint64_t now_us, send_fn send, void *ctx,
              const uint8_t *pkt, size_t len) {
    (void)tb;
    (void)now_us;
    (void)send;
    (void)ctx;
    (void)pkt;
    (void)len;
    TODO();
}
