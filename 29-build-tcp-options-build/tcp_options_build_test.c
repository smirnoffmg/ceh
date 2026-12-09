#include "tcp_options_build.h"
#include "../common/test.h"

/* Эталон посчитан независимым скриптом на Python (RFC 793, RFC 7323, RFC 2018), не вручную.
 * MSS 1460 (kind 2, len 4), SACK-Permitted (kind 4, len 2), Timestamps (kind 8, len 10),
 * Window Scale 7 (kind 3, len 3), затем один байт 0x00 до кратности 4. Итого 20 байт. */
static const uint8_t kWant[20] = {
    0x02, 0x04, 0x05, 0xb4,
    0x04, 0x02,
    0x08, 0x0a, 0x01, 0x02, 0x03, 0x04, 0x00, 0x00, 0x00, 0x00,
    0x03, 0x03, 0x07,
    0x00
};

static void TestAllOptionsPaddedWithZero(void) {
    const tcp_options_t opts = {
        .has_mss = true, .mss = 1460,
        .has_sack_permitted = true,
        .has_timestamps = true, .tsval = 0x01020304, .tsecr = 0,
        .has_wscale = true, .wscale = 7,
    };
    uint8_t buf[TCP_OPTIONS_MAX_LEN];
    int n = tcp_options_encode(buf, sizeof buf, &opts);
    CHECK_EQ_INT(n, sizeof kWant);
    CHECK_EQ_MEM(buf, kWant, sizeof kWant);
    CHECK_EQ_INT(tcp_data_offset((size_t)n), 10);
}

int main(void) {
    RUN(TestAllOptionsPaddedWithZero);
    return TEST_MAIN_RESULT();
}
