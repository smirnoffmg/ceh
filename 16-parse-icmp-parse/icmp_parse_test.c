#include "icmp_parse.h"
#include "../common/test.h"

static void TestEchoRequest(void) {
    const uint8_t buf[] = {
        0x08, 0x00, 0x12, 0x34, 0x1c, 0x46, 0x00, 0x01,
        0x61, 0x62, 0x63, 0x64
    };
    icmp_header_t h;
    CHECK_EQ_INT(icmp_parse(buf, sizeof buf, &h), 0);
    CHECK_EQ_INT(h.type, 8);
    CHECK_EQ_INT(h.code, 0);
    CHECK_EQ_INT(h.checksum, 0x1234);
    CHECK_EQ_INT(h.id, 0x1c46);
    CHECK_EQ_INT(h.seq, 1);
}

int main(void) {
    RUN(TestEchoRequest);
    return TEST_MAIN_RESULT();
}
