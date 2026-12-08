#include "eth_parse.h"
#include "../common/test.h"

static void TestArpBroadcast(void) {
    uint8_t frame[] = {
        0xff, 0xff, 0xff, 0xff, 0xff, 0xff, /* dst: широковещательный */
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55, /* src */
        0x08, 0x06,                         /* ethertype: ARP */
        0xde, 0xad, 0xbe, 0xef              /* "payload", парсер его не трогает */
    };
    eth_header_t h;
    int rc = eth_parse(frame, sizeof frame, &h);

    CHECK_EQ_INT(rc, 0);
    uint8_t want_dst[6] = {0xff, 0xff, 0xff, 0xff, 0xff, 0xff};
    uint8_t want_src[6] = {0x00, 0x11, 0x22, 0x33, 0x44, 0x55};
    CHECK_EQ_MEM(h.dst_mac, want_dst, 6);
    CHECK_EQ_MEM(h.src_mac, want_src, 6);
    CHECK_EQ_INT(h.ethertype, ETHERTYPE_ARP);
}

static void TestIPv4Ethertype(void) {
    uint8_t frame[] = {
        0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff,
        0x11, 0x22, 0x33, 0x44, 0x55, 0x66,
        0x08, 0x00
    };
    eth_header_t h;
    CHECK_EQ_INT(eth_parse(frame, sizeof frame, &h), 0);
    CHECK_EQ_INT(h.ethertype, ETHERTYPE_IPV4);
}

static void TestEthertypeBothBytesNonZero(void) {
    uint8_t frame[] = {
        0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff,
        0x11, 0x22, 0x33, 0x44, 0x55, 0x66,
        0x86, 0xdd                          /* ethertype: IPv6, big-endian */
    };
    eth_header_t h;
    CHECK_EQ_INT(eth_parse(frame, sizeof frame, &h), 0);
    CHECK_EQ_INT(h.ethertype, 0x86DD);
}

static void TestTooShort(void) {
    uint8_t frame[13] = {0};
    eth_header_t h;
    CHECK_EQ_INT(eth_parse(frame, sizeof frame, &h), -1);
}

static void TestExactLength(void) {
    uint8_t frame[14] = {
        1, 2, 3, 4, 5, 6,
        7, 8, 9, 10, 11, 12,
        0x08, 0x00
    };
    eth_header_t h;
    CHECK_EQ_INT(eth_parse(frame, sizeof frame, &h), 0);
}

int main(void) {
    RUN(TestArpBroadcast);
    RUN(TestIPv4Ethertype);
    RUN(TestEthertypeBothBytesNonZero);
    RUN(TestTooShort);
    RUN(TestExactLength);
    return TEST_MAIN_RESULT();
}
