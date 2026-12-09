#include "udp_build.h"
#include "../common/test.h"

/* Эталоны посчитаны независимым скриптом на Python (RFC 768, RFC 1071), не вручную.
 * Второй случай подобран так, что посчитанная сумма равна 0: передаётся 0xffff. */
static const uint8_t kWantNormal[10] = {
    0x30, 0x39, 0x00, 0x35, 0x00, 0x0a, 0x5a, 0x07, 0x61, 0x62
};
static const uint8_t kWantZeroSum[10] = {
    0x30, 0x39, 0x00, 0x35, 0x00, 0x0a, 0xff, 0xff, 0xbb, 0x69
};

static void TestDatagramChecksumAndZeroRule(void) {
    const uint8_t src[4] = {10, 0, 0, 1};
    const uint8_t dst[4] = {10, 0, 0, 2};
    const uint8_t ab[2] = {0x61, 0x62};
    const uint8_t zero_payload[2] = {0xbb, 0x69};
    uint8_t buf[64];

    CHECK_EQ_INT(udp_build_datagram(buf, sizeof buf, src, dst, 12345, 53,
                                    ab, sizeof ab),
                 sizeof kWantNormal);
    CHECK_EQ_MEM(buf, kWantNormal, sizeof kWantNormal);

    CHECK_EQ_INT(udp_build_datagram(buf, sizeof buf, src, dst, 12345, 53,
                                    zero_payload, sizeof zero_payload),
                 sizeof kWantZeroSum);
    CHECK_EQ_MEM(buf, kWantZeroSum, sizeof kWantZeroSum);
}

int main(void) {
    RUN(TestDatagramChecksumAndZeroRule);
    return TEST_MAIN_RESULT();
}
