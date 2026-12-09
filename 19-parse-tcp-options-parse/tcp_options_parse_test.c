#include "tcp_options_parse.h"
#include "../common/test.h"

static void TestSynOptions(void) {
    const uint8_t buf[] = {
        0x02, 0x04, 0x05, 0xb4,
        0x01,
        0x04, 0x02,
        0x08, 0x0a, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00,
        0x01,
        0x03, 0x03, 0x07,
        0x00
    };
    tcp_options_t o;
    CHECK_EQ_INT(tcp_options_parse(buf, sizeof buf, &o), 0);
    CHECK_EQ_INT(o.has_mss, 1);
    CHECK_EQ_INT(o.mss, 1460);
    CHECK_EQ_INT(o.sack_permitted, 1);
    CHECK_EQ_INT(o.has_timestamps, 1);
    CHECK_EQ_INT(o.ts_val, 1);
    CHECK_EQ_INT(o.ts_ecr, 0);
    CHECK_EQ_INT(o.has_window_scale, 1);
    CHECK_EQ_INT(o.window_scale, 7);
}

int main(void) {
    RUN(TestSynOptions);
    return TEST_MAIN_RESULT();
}
