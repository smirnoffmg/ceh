#ifndef ARP_BUILD_H
#define ARP_BUILD_H

#include <stdint.h>

#define ARP_PACKET_LEN 28

/* Собирает ARP-ответ (oper=2, HTYPE=1 Ethernet, PTYPE=0x0800 IPv4) в out.
 * out должен вмещать ARP_PACKET_LEN байт. */
void arp_build_reply(uint8_t out[ARP_PACKET_LEN],
                      const uint8_t sender_ha[6], const uint8_t sender_ip[4],
                      const uint8_t target_ha[6], const uint8_t target_ip[4]);

#endif
