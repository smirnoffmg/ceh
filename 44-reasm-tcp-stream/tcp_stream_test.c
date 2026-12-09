#include "tcp_stream.h"
#include "../common/test.h"

/* Сегменты стоят на границе 2^32: первый байт потока seq=0xFFFFFFF8, байты 8..15
 * идут с seq=0x00000000 (проверено скриптом Python в /tmp). */
/* static: состояние потока держит буферы ~40 КБ, на стеке не держим. */
static tcp_stream_t s;

static void TestOutOfOrderAcrossWrap(void) {
    uint8_t got[16];
    tcp_stream_init(&s, 0xFFFFFFF8u);
    CHECK_EQ_INT(tcp_stream_add(&s, 0x00000000u, (const uint8_t *)"IJKLMNOP", 8), TCPRS_OK);
    CHECK_EQ_INT(tcp_stream_read(&s, got, sizeof got), 0);
    CHECK_EQ_INT(tcp_stream_add(&s, 0xFFFFFFF8u, (const uint8_t *)"ABCDEFGH", 8), TCPRS_OK);
    CHECK_EQ_INT(tcp_stream_read(&s, got, sizeof got), 16);
    CHECK_EQ_MEM(got, "ABCDEFGHIJKLMNOP", 16);
}

int main(void) {
    RUN(TestOutOfOrderAcrossWrap);
    return TEST_MAIN_RESULT();
}
