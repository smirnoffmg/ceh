#include "pcap_sniff.h"
#include "../common/test.h"

/* Фиктивный источник: массив буферов + позиция. Подменяет собой libpcap. */
typedef struct {
    const uint8_t **bufs;
    const size_t *lens;
    int count;
    int pos;
    int fail_at; /* -1 = никогда не падать, иначе индекс вызова с ошибкой */
} fake_source_t;

static int fake_next(void *source, const uint8_t **data, size_t *len) {
    fake_source_t *s = (fake_source_t *)source;
    if (s->pos == s->fail_at) {
        return -1;
    }
    if (s->pos >= s->count) {
        return 0;
    }
    *data = s->bufs[s->pos];
    *len = s->lens[s->pos];
    s->pos++;
    return 1;
}

static int g_cb_calls;
static size_t g_last_len;

static void counting_cb(const uint8_t *data, size_t len, void *ctx) {
    (void)data;
    (void)ctx;
    g_cb_calls++;
    g_last_len = len;
}

static void TestCallsCallbackForEachPacket(void) {
    uint8_t p1[] = {1, 2, 3};
    uint8_t p2[] = {4, 5};
    const uint8_t *bufs[] = {p1, p2};
    size_t lens[] = {sizeof p1, sizeof p2};
    fake_source_t src = {bufs, lens, 2, 0, -1};

    g_cb_calls = 0;
    int n = sniff_n(&src, fake_next, 5, counting_cb, NULL);

    CHECK_EQ_INT(n, 2);
    CHECK_EQ_INT(g_cb_calls, 2);
    CHECK_EQ_INT(g_last_len, sizeof p2);
}

static void TestStopsAtRequestedCount(void) {
    uint8_t p1[] = {1};
    const uint8_t *bufs[] = {p1, p1, p1, p1, p1};
    size_t lens[] = {1, 1, 1, 1, 1};
    fake_source_t src = {bufs, lens, 5, 0, -1};

    g_cb_calls = 0;
    int n = sniff_n(&src, fake_next, 3, counting_cb, NULL);

    CHECK_EQ_INT(n, 3);
    CHECK_EQ_INT(g_cb_calls, 3);
    CHECK_EQ_INT(src.pos, 3); /* остальные два пакета не тронуты */
}

static void TestSourceExhaustedEarly(void) {
    uint8_t p1[] = {1};
    const uint8_t *bufs[] = {p1};
    size_t lens[] = {1};
    fake_source_t src = {bufs, lens, 1, 0, -1};

    g_cb_calls = 0;
    int n = sniff_n(&src, fake_next, 10, counting_cb, NULL);

    CHECK_EQ_INT(n, 1);
    CHECK_EQ_INT(g_cb_calls, 1);
}

static void TestErrorStopsImmediately(void) {
    uint8_t p1[] = {1};
    const uint8_t *bufs[] = {p1, p1, p1};
    size_t lens[] = {1, 1, 1};
    fake_source_t src = {bufs, lens, 3, 0, 1}; /* падает на втором вызове (индекс 1) */

    g_cb_calls = 0;
    int n = sniff_n(&src, fake_next, 10, counting_cb, NULL);

    CHECK_EQ_INT(n, 1); /* успел получить только первый пакет */
    CHECK_EQ_INT(g_cb_calls, 1);
}

int main(void) {
    RUN(TestCallsCallbackForEachPacket);
    RUN(TestStopsAtRequestedCount);
    RUN(TestSourceExhaustedEarly);
    RUN(TestErrorStopsImmediately);
    return TEST_MAIN_RESULT();
}
