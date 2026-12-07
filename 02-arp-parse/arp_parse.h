#ifndef ARP_PARSE_H
#define ARP_PARSE_H

#include <stdint.h>
#include <stddef.h>

#define ARP_PACKET_LEN 28
#define ARP_OPER_REQUEST 1
#define ARP_OPER_REPLY   2

typedef struct {
    uint16_t htype;
    uint16_t ptype;
    uint8_t  hlen;
    uint8_t  plen;
    uint16_t oper;
    uint8_t  sender_ha[6];
    uint8_t  sender_ip[4];
    uint8_t  target_ha[6];
    uint8_t  target_ip[4];
} arp_packet_t;

int arp_parse(const uint8_t *buf, size_t len, arp_packet_t *out);

/* true для gratuitous ARP в строгом смысле (Fall & Stevens, разд. 4.8):
 * ответ, где sender_ip == target_ip — самообъявление адреса, а не ответ на
 * чей-то запрос. Это другая форма, чем подделанный ответ arpspoof (задача 06):
 * там sender_ip — настоящий адрес жертвы/шлюза, подделан только sender_ha,
 * и по одному пакету это не отличить — см. задачу 12. */
int arp_is_gratuitous(const arp_packet_t *pkt);

#endif
