#ifndef RATE_LIMITED_SEND_H
#define RATE_LIMITED_SEND_H

#include <stdint.h>
#include <stddef.h>

/* Возвращает 0 при успехе, -1 при ошибке отправки. */
typedef int (*send_fn)(void *ctx, const uint8_t *pkt, size_t len);

typedef struct {
    uint32_t rate_pps;
    uint32_t burst;
    uint64_t credit;   /* единица: 1e-6 пакета, чтобы не терять дробные токены */
    uint64_t last_us;
} token_bucket_t;

void token_bucket_init(token_bucket_t *tb, uint32_t rate_pps, uint32_t burst, uint64_t now_us);

/* 1 — отправлено и токен списан; 0 — токенов нет, send не вызывался;
 * -1 — send вернул ошибку, токен не списан. */
int rate_send(token_bucket_t *tb, uint64_t now_us, send_fn send, void *ctx,
              const uint8_t *pkt, size_t len);

#endif
