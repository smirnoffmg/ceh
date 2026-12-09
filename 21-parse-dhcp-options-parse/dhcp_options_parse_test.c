#include "dhcp_options_parse.h"
#include "../common/test.h"

static void TestAckWithServerAndLease(void) {
    const uint8_t buf[] = {
        0x63, 0x82, 0x53, 0x63,
        0x35, 0x01, 0x05,
        0x36, 0x04, 0xc0, 0xa8, 0x01, 0x01,
        0x33, 0x04, 0x00, 0x01, 0x51, 0x80,
        0xff
    };
    const uint8_t want_server[4] = {0xc0, 0xa8, 0x01, 0x01};
    dhcp_options_t o;
    CHECK_EQ_INT(dhcp_options_parse(buf, sizeof buf, &o), 0);
    CHECK_EQ_INT(o.message_type, 5);
    CHECK_EQ_MEM(o.server_id, want_server, 4);
    CHECK_EQ_INT(o.lease_time, 86400);
}

int main(void) {
    RUN(TestAckWithServerAndLease);
    return TEST_MAIN_RESULT();
}
