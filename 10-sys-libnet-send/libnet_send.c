#include "libnet_send.h"
#include "../common/todo.h"

int spoof_send(const uint8_t *frame, size_t len, int count,
                send_fn send, void *ctx, int *sent_out) {
    (void)frame;
    (void)len;
    (void)count;
    (void)send;
    (void)ctx;
    (void)sent_out;
    TODO();
}
