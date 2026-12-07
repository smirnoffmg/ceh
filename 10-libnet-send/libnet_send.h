#ifndef LIBNET_SEND_H
#define LIBNET_SEND_H

#include <stdint.h>
#include <stddef.h>

typedef int (*send_fn)(const uint8_t *frame, size_t len, void *ctx);

int spoof_send(const uint8_t *frame, size_t len, int count,
                send_fn send, void *ctx, int *sent_out);

#endif
