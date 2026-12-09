#include "arp_parse.h"
#include <stdint.h>
#include <string.h>

int arp_parse(const uint8_t *buf, size_t len, arp_packet_t *out) {
  if (len < ARP_PACKET_LEN) {
    return -1;
  }

  out->htype = (uint16_t)((buf[0] << 8) | buf[1]);
  out->ptype = (uint16_t)((buf[2] << 8) | buf[3]);
  out->hlen = buf[4];
  out->plen = buf[5];
  out->oper = (uint16_t)((buf[6] << 8) | buf[7]);

  memcpy(out->sender_ha, buf + 8, 6);
  memcpy(out->sender_ip, buf + 14, 4);
  memcpy(out->target_ha, buf + 18, 6);
  memcpy(out->target_ip, buf + 24, 4);

  return 0;
}

int arp_is_gratuitous(const arp_packet_t *pkt) {
  return memcmp(pkt->sender_ip, pkt->target_ip, 4) == 0;
}
