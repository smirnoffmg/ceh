#include "ipv4_build.h"
#include "../common/test.h"

/* Эталон посчитан независимым скриптом на Python (RFC 791, RFC 1071), не вручную.
 * 10.0.0.1 -> 10.0.0.2, protocol 17 (UDP), payload 8 байт, ttl 64, ident 0x1c46. */
static const uint8_t kWant[IPV4_HEADER_LEN] = {
    0x45, 0x00, 0x00, 0x1c, 0x1c, 0x46, 0x00, 0x00,
    0x40, 0x11, 0x4a, 0x89, 0x0a, 0x00, 0x00, 0x01,
    0x0a, 0x00, 0x00, 0x02
};

static void TestHeaderWithChecksum(void) {
    const uint8_t src[4] = {10, 0, 0, 1};
    const uint8_t dst[4] = {10, 0, 0, 2};
    uint8_t buf[IPV4_HEADER_LEN];
    ipv4_build_header(buf, src, dst, 17, 8, 64, 0x1c46);
    CHECK_EQ_MEM(buf, kWant, sizeof kWant);
}

int main(void) {
    RUN(TestHeaderWithChecksum);
    return TEST_MAIN_RESULT();
}
