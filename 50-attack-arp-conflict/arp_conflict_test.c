#include "arp_conflict.h"
#include "../common/test.h"

/* Эталон: htype 1, ptype 0x0800, hlen 6, plen 4, op 1 (request), sender MAC
 * 02:00:00:00:00:66, sender IP == target IP == 192.168.1.10, target MAC нули.
 * Посчитан независимым скриптом (см. README). */
static const uint8_t kAnnounce[ARP_CONFLICT_LEN] = {
    0x00, 0x01, 0x08, 0x00, 0x06, 0x04, 0x00, 0x01, 0x02, 0x00, 0x00, 0x00,
    0x00, 0x66, 0xc0, 0xa8, 0x01, 0x0a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xc0, 0xa8, 0x01, 0x0a,
};

static void TestBuildsAnnouncementForVictimIp(void) {
    const uint8_t own_mac[6] = {0x02, 0x00, 0x00, 0x00, 0x00, 0x66};
    const uint8_t victim_ip[4] = {192, 168, 1, 10};
    uint8_t out[ARP_CONFLICT_LEN];

    CHECK_EQ_INT(arp_conflict_build(own_mac, victim_ip, out, sizeof out),
                 ARP_CONFLICT_LEN);
    CHECK_EQ_MEM(out, kAnnounce, ARP_CONFLICT_LEN);

    uint8_t small[ARP_CONFLICT_LEN - 1];
    CHECK_EQ_INT(arp_conflict_build(own_mac, victim_ip, small, sizeof small), -1);
}

int main(void) {
    RUN(TestBuildsAnnouncementForVictimIp);
    return TEST_MAIN_RESULT();
}
