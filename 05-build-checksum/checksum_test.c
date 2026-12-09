#include "checksum.h"
#include "../common/test.h"

static void TestEvenLength(void) {
    /* значение рассчитано независимым скриптом на Python (RFC 1071), см. README */
    uint8_t buf[] = {0x00, 0x01, 0xf2, 0x03, 0xf4, 0xf5, 0xf6, 0xf7};
    CHECK_EQ_INT(checksum16(buf, sizeof buf), 0x220d);
}

static void TestOddLengthPadsWithZero(void) {
    uint8_t buf[] = {0x01, 0x02, 0x03};
    CHECK_EQ_INT(checksum16(buf, sizeof buf), 0xfbfd);
}

static void TestVerifyingRealHeaderGivesZero(void) {
    /* тот же заголовок IPv4, что и в задаче 03: контрольная сумма в нём уже
     * верна, поэтому сумма всего заголовка целиком (включая поле checksum)
     * должна дать 0 — так стек проверяет пакет на приёме, не пересчитывая
     * заново поле по отдельности. */
    uint8_t ipv4_header[20] = {
        0x45, 0x00, 0x00, 0x28, 0x12, 0x34, 0x40, 0x00,
        0x40, 0x06, 0x14, 0x88, 0x0a, 0x00, 0x00, 0x14,
        0x0a, 0x00, 0x00, 0x01
    };
    CHECK_EQ_INT(checksum16(ipv4_header, sizeof ipv4_header), 0);
}

static void TestCorruptedHeaderGivesNonzero(void) {
    uint8_t ipv4_header[20] = {
        0x45, 0x00, 0x00, 0x28, 0x12, 0x34, 0x40, 0x00,
        0x40, 0x06, 0x14, 0x88, 0x0a, 0x00, 0x00, 0x14,
        0x0a, 0x00, 0x00, 0x01
    };
    ipv4_header[15] ^= 0x01;
    CHECK(checksum16(ipv4_header, sizeof ipv4_header) != 0);
}

int main(void) {
    RUN(TestEvenLength);
    RUN(TestOddLengthPadsWithZero);
    RUN(TestVerifyingRealHeaderGivesZero);
    RUN(TestCorruptedHeaderGivesNonzero);
    return TEST_MAIN_RESULT();
}
