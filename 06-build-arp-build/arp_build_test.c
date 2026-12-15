#include "arp_build.h"
#include "../common/test.h"

/* Тот же эталонный ответ, что и в задаче 02 (kReply), но здесь он получен
 * сборкой из отдельных полей, а не из литерала — проверка через
 * независимое направление (сборка, не повторный разбор). */
static const uint8_t kExpected[ARP_PACKET_LEN] = {
    0x00, 0x01,
    0x08, 0x00,
    0x06, 0x04,
    0x00, 0x02,
    0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff,
    10, 0, 0, 1,
    0x00, 0x11, 0x22, 0x33, 0x44, 0x55,
    10, 0, 0, 20};

static void TestMatchesReferenceBytes(void)
{
    uint8_t sender_ha[6] = {0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff};
    uint8_t sender_ip[4] = {10, 0, 0, 1};
    uint8_t target_ha[6] = {0x00, 0x11, 0x22, 0x33, 0x44, 0x55};
    uint8_t target_ip[4] = {10, 0, 0, 20};

    uint8_t buf[ARP_PACKET_LEN];
    arp_outbuf_t out = {buf, sizeof buf, 0};
    CHECK_EQ_INT(arp_build_reply(&out, sender_ha, sender_ip, target_ha, target_ip), 0);
    CHECK_EQ_INT(out.len, ARP_PACKET_LEN);

    CHECK_EQ_MEM(buf, kExpected, ARP_PACKET_LEN);
}

static void TestRejectsBufferSmallerThanPacket(void)
{
    uint8_t sender_ha[6] = {0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff};
    uint8_t sender_ip[4] = {10, 0, 0, 1};
    uint8_t target_ha[6] = {0x00, 0x11, 0x22, 0x33, 0x44, 0x55};
    uint8_t target_ip[4] = {10, 0, 0, 20};

    uint8_t buf[ARP_PACKET_LEN - 1];
    arp_outbuf_t out = {buf, sizeof buf, 0};
    CHECK_EQ_INT(arp_build_reply(&out, sender_ha, sender_ip, target_ha, target_ip), -1);
    CHECK_EQ_INT(out.len, 0);
}

static void TestSpoofedShapeGratuitousHa(void)
{
    /* Форма атаки arpspoof: sender_ip — настоящий IP шлюза (10.0.0.1),
     * sender_ha — MAC атакующего (не настоящий MAC владельца 10.0.0.1).
     * Это не gratuitous ARP в строгом смысле (sender_ip != target_ip,
     * см. задачу 02) — именно так arpspoof и выглядит в реальном захвате. */
    uint8_t attacker_mac[6] = {0xde, 0xad, 0xbe, 0xef, 0x00, 0x01};
    uint8_t gateway_ip[4] = {10, 0, 0, 1};
    uint8_t victim_ha[6] = {0x00, 0x11, 0x22, 0x33, 0x44, 0x55};
    uint8_t victim_ip[4] = {10, 0, 0, 20};

    uint8_t buf[ARP_PACKET_LEN];
    arp_outbuf_t out = {buf, sizeof buf, 0};
    arp_build_reply(&out, attacker_mac, gateway_ip, victim_ha, victim_ip);

    CHECK_EQ_MEM(buf + 8, attacker_mac, 6);  /* sender_ha смещение 8 */
    CHECK_EQ_MEM(buf + 14, gateway_ip, 4);   /* sender_ip смещение 14 */
    CHECK(buf[6] == 0x00 && buf[7] == 0x02); /* oper = reply */
}

int main(void)
{
    RUN(TestMatchesReferenceBytes);
    RUN(TestRejectsBufferSmallerThanPacket);
    RUN(TestSpoofedShapeGratuitousHa);
    return TEST_MAIN_RESULT();
}
