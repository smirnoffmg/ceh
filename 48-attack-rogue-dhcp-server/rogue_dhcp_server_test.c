#include "rogue_dhcp_server.h"
#include "../common/test.h"

/* Эталон посчитан независимым скриптом (Python struct), см. README. Начинается
 * с magic cookie 99.130.83.99 и покрывает опции 53, 54, 51, 1, 3 и END. */
static const uint8_t kOptionsTail[32] = {
    0x63, 0x82, 0x53, 0x63, 0x35, 0x01, 0x02, 0x36, 0x04, 0xc0, 0xa8, 0x01,
    0x01, 0x33, 0x04, 0x00, 0x01, 0x51, 0x80, 0x01, 0x04, 0xff, 0xff, 0xff,
    0x00, 0x03, 0x04, 0xc0, 0xa8, 0x01, 0x01, 0xff,
};

static void TestBuildsOfferWithOptions(void) {
    rogue_offer_t p = {
        .server_ip = {192, 168, 1, 1},
        .client_mac = {0x00, 0x11, 0x22, 0x33, 0x44, 0x55},
        .xid = 0x12345678,
        .offered_ip = {192, 168, 1, 66},
        .subnet_mask = {255, 255, 255, 0},
        .router = {192, 168, 1, 1},
        .lease_sec = 86400,
    };
    uint8_t out[ROGUE_DHCP_OFFER_LEN];

    CHECK_EQ_INT(rogue_dhcp_build_offer(&p, out, sizeof out), ROGUE_DHCP_OFFER_LEN);
    CHECK_EQ_INT(out[0], 2);   /* op: BOOTREPLY */
    CHECK_EQ_INT(out[1], 1);   /* htype: Ethernet */
    CHECK_EQ_INT(out[2], 6);   /* hlen */
    CHECK_EQ_MEM(out + 4, "\x12\x34\x56\x78", 4);
    CHECK_EQ_MEM(out + 16, p.offered_ip, 4);   /* yiaddr */
    CHECK_EQ_MEM(out + 28, p.client_mac, 6);   /* chaddr */
    CHECK_EQ_MEM(out + 236, kOptionsTail, sizeof kOptionsTail);

    uint8_t small[ROGUE_DHCP_OFFER_LEN - 1];
    CHECK_EQ_INT(rogue_dhcp_build_offer(&p, small, sizeof small), -1);
}

int main(void) {
    RUN(TestBuildsOfferWithOptions);
    return TEST_MAIN_RESULT();
}
