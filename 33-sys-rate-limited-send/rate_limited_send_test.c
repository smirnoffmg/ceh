#include "rate_limited_send.h"
#include "../common/test.h"

/* Фиктивный сокет: считает вызовы send_fn. Граница системы — только send. */
typedef struct {
    int calls;
} fake_nic_t;

static int fake_send(void *ctx, const uint8_t *pkt, size_t len) {
    (void)pkt;
    (void)len;
    ((fake_nic_t *)ctx)->calls++;
    return 0;
}

/* Скорость 10 пакетов/с, ведро на 1 пакет, попытка каждую миллисекунду в окне [0, 1 с).
 * Ожидаем ровно 10 отправок: по одной на каждые 100 мс. */
static void TestNoMoreThanRatePerSecond(void) {
    token_bucket_t tb;
    fake_nic_t nic = {0};
    const uint8_t pkt[] = {0};

    token_bucket_init(&tb, 10, 1, 0);
    for (uint64_t t = 0; t < 1000000; t += 1000) {
        rate_send(&tb, t, fake_send, &nic, pkt, sizeof pkt);
    }
    CHECK_EQ_INT(nic.calls, 10);
}

int main(void) {
    RUN(TestNoMoreThanRatePerSecond);
    return TEST_MAIN_RESULT();
}
