#include "udp_parse.h"
#include "../common/test.h"

static void TestDatagram(void) {
    const uint8_t buf[] = {
        0x00, 0x35, 0xc3, 0x50, 0x00, 0x0c, 0xab, 0xcd,
        0x64, 0x61, 0x74, 0x61
    };
    udp_header_t h;
    CHECK_EQ_INT(udp_parse(buf, sizeof buf, &h), 0);
    CHECK_EQ_INT(h.src_port, 53);
    CHECK_EQ_INT(h.dst_port, 50000);
    CHECK_EQ_INT(h.length, 12);
    CHECK_EQ_INT(h.checksum, 0xabcd);
}

int main(void) {
    RUN(TestDatagram);
    return TEST_MAIN_RESULT();
}
