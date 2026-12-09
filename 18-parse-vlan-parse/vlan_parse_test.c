#include "vlan_parse.h"
#include "../common/test.h"

static void TestArpOnVlan2(void) {
    const uint8_t frame[] = {
        0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55,
        0x81, 0x00,
        0x00, 0x02,
        0x08, 0x06,
        0x00, 0x00, 0x00, 0x00
    };
    vlan_frame_t f;
    CHECK_EQ_INT(vlan_parse(frame, sizeof frame, &f), 0);
    CHECK_EQ_INT(f.pcp, 0);
    CHECK_EQ_INT(f.dei, 0);
    CHECK_EQ_INT(f.vid, 2);
    CHECK_EQ_INT(f.inner_ethertype, 0x0806);
}

int main(void) {
    RUN(TestArpOnVlan2);
    return TEST_MAIN_RESULT();
}
