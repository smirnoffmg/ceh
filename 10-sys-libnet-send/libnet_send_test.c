#include "libnet_send.h"
#include "../common/test.h"

static int g_calls;
static int g_fail_at; /* -1 = никогда не падать */

static int fake_send(const uint8_t *frame, size_t len, void *ctx) {
    (void)frame;
    (void)len;
    (void)ctx;
    int this_call = g_calls;
    g_calls++;
    if (this_call == g_fail_at) {
        return -1;
    }
    return 0;
}

static void TestAllSucceed(void) {
    g_calls = 0;
    g_fail_at = -1;
    uint8_t frame[] = {1, 2, 3};
    int sent = -999;

    int rc = spoof_send(frame, sizeof frame, 5, fake_send, NULL, &sent);

    CHECK_EQ_INT(rc, 0);
    CHECK_EQ_INT(sent, 5);
    CHECK_EQ_INT(g_calls, 5);
}

static void TestZeroCountDoesNotCallSend(void) {
    g_calls = 0;
    g_fail_at = -1;
    uint8_t frame[] = {1};
    int sent = -999;

    int rc = spoof_send(frame, sizeof frame, 0, fake_send, NULL, &sent);

    CHECK_EQ_INT(rc, 0);
    CHECK_EQ_INT(sent, 0);
    CHECK_EQ_INT(g_calls, 0);
}

static void TestStopsOnFirstFailure(void) {
    g_calls = 0;
    g_fail_at = 2; /* третий вызов (индекс 2) падает */
    uint8_t frame[] = {1};
    int sent = -999;

    int rc = spoof_send(frame, sizeof frame, 5, fake_send, NULL, &sent);

    CHECK_EQ_INT(rc, -1);
    CHECK_EQ_INT(sent, 2);  /* два успешных до сбоя, сам неудачный не считается */
    CHECK_EQ_INT(g_calls, 3); /* попытки 0 и 1 успешны, попытка 2 — неудачная и последняя */
}

static void TestSentOutOptional(void) {
    g_calls = 0;
    g_fail_at = -1;
    uint8_t frame[] = {1};
    /* sent_out == NULL не должен приводить к падению */
    int rc = spoof_send(frame, sizeof frame, 3, fake_send, NULL, NULL);
    CHECK_EQ_INT(rc, 0);
}

int main(void) {
    RUN(TestAllSucceed);
    RUN(TestZeroCountDoesNotCallSend);
    RUN(TestStopsOnFirstFailure);
    RUN(TestSentOutOptional);
    return TEST_MAIN_RESULT();
}
