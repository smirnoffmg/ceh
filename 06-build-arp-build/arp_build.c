#include "arp_build.h"
#include "../common/todo.h"

void arp_build_reply(uint8_t out[ARP_PACKET_LEN],
                      const uint8_t sender_ha[6], const uint8_t sender_ip[4],
                      const uint8_t target_ha[6], const uint8_t target_ip[4]) {
    (void)out;
    (void)sender_ha;
    (void)sender_ip;
    (void)target_ha;
    (void)target_ip;
    TODO();
}
