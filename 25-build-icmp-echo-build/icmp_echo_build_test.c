#include "icmp_echo_build.h"
#include "../common/test.h"

/* Эталон посчитан независимым скриптом на Python (RFC 792, RFC 1071), не вручную.
 * Полезная нагрузка нечётной длины (5 байт): проверяет дополнение нулём. */
static const uint8_t kWant[13] = {
    0x08, 0x00, 0xa1, 0xf8, 0x12, 0x34, 0x00, 0x01,
    0x68, 0x65, 0x6c, 0x6c, 0x6f
};

static void TestEchoRequestOddPayload(void) {
    const uint8_t payload[5] = {0x68, 0x65, 0x6c, 0x6c, 0x6f};
    uint8_t buf[64];
    CHECK_EQ_INT(icmp_build_echo_request(buf, sizeof buf, 0x1234, 1,
                                         payload, sizeof payload),
                 sizeof kWant);
    CHECK_EQ_MEM(buf, kWant, sizeof kWant);
}

int main(void) {
    RUN(TestEchoRequestOddPayload);
    return TEST_MAIN_RESULT();
}
