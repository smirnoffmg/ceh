#include "arp_parse.h"
#include "../common/test.h"

/* Реальный ARP-ответ: кто-то (10.0.0.1, aa:bb:cc:dd:ee:ff) отвечает на
 * запрос "кто имеет 10.0.0.1" от 10.0.0.20 (00:11:22:33:44:55). */
static const uint8_t kReply[ARP_PACKET_LEN] = {
    0x00, 0x01,                         /* htype = 1 (Ethernet) */
    0x08, 0x00,                         /* ptype = IPv4 */
    0x06, 0x04,                         /* hlen=6, plen=4 */
    0x00, 0x02,                         /* oper = 2 (reply) */
    0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff, /* sender ha */
    10, 0, 0, 1,                        /* sender ip */
    0x00, 0x11, 0x22, 0x33, 0x44, 0x55, /* target ha */
    10, 0, 0, 20                        /* target ip */
};

static void TestParsesReply(void) {
    arp_packet_t p;
    CHECK_EQ_INT(arp_parse(kReply, sizeof kReply, &p), 0);
    CHECK_EQ_INT(p.htype, 1);
    CHECK_EQ_INT(p.ptype, 0x0800);
    CHECK_EQ_INT(p.hlen, 6);
    CHECK_EQ_INT(p.plen, 4);
    CHECK_EQ_INT(p.oper, ARP_OPER_REPLY);
    uint8_t want_sha[6] = {0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff};
    uint8_t want_sip[4] = {10, 0, 0, 1};
    CHECK_EQ_MEM(p.sender_ha, want_sha, 6);
    CHECK_EQ_MEM(p.sender_ip, want_sip, 4);
}

static void TestTooShort(void) {
    uint8_t buf[ARP_PACKET_LEN - 1] = {0};
    arp_packet_t p;
    CHECK_EQ_INT(arp_parse(buf, sizeof buf, &p), -1);
}

static void TestRequestHasZeroTargetHa(void) {
    uint8_t req[ARP_PACKET_LEN];
    memcpy(req, kReply, ARP_PACKET_LEN);
    req[7] = 0x01; /* oper = request */
    memset(req + 18, 0, 6); /* target_ha неизвестен в запросе (смещение 18, не 14) */

    arp_packet_t p;
    CHECK_EQ_INT(arp_parse(req, sizeof req, &p), 0);
    CHECK_EQ_INT(p.oper, ARP_OPER_REQUEST);
    uint8_t zero[6] = {0};
    CHECK_EQ_MEM(p.target_ha, zero, 6);
}

static void TestGratuitousDetected(void) {
    uint8_t g[ARP_PACKET_LEN];
    memcpy(g, kReply, ARP_PACKET_LEN);
    /* sender_ip == target_ip: самообъявление, не ответ на чужой запрос */
    memcpy(g + 24, g + 14, 4);

    arp_packet_t p;
    CHECK_EQ_INT(arp_parse(g, sizeof g, &p), 0);
    CHECK(arp_is_gratuitous(&p));
}

static void TestOrdinaryReplyIsNotGratuitous(void) {
    arp_packet_t p;
    CHECK_EQ_INT(arp_parse(kReply, sizeof kReply, &p), 0);
    /* sender_ip (10.0.0.1) != target_ip (10.0.0.20) — обычный ответ */
    CHECK(!arp_is_gratuitous(&p));
}

int main(void) {
    RUN(TestParsesReply);
    RUN(TestTooShort);
    RUN(TestRequestHasZeroTargetHa);
    RUN(TestGratuitousDetected);
    RUN(TestOrdinaryReplyIsNotGratuitous);
    return TEST_MAIN_RESULT();
}
