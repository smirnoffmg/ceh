#ifndef ARP_BUILD_H
#define ARP_BUILD_H

#include <stdint.h>
#include <stddef.h>

#define ARP_PACKET_LEN 28

typedef struct {
    uint8_t *data;
    size_t   cap;
    size_t   len;
} arp_outbuf_t;

/* Собирает ARP-ответ (oper=2, HTYPE=1 Ethernet, PTYPE=0x0800 IPv4) в out->data.
 * Возвращает 0 и выставляет out->len = ARP_PACKET_LEN; если out->cap меньше
 * ARP_PACKET_LEN, возвращает -1 и не трогает ни данные, ни out->len. */
int arp_build_reply(arp_outbuf_t *out,
                    const uint8_t sender_ha[6], const uint8_t sender_ip[4],
                    const uint8_t target_ha[6], const uint8_t target_ip[4]);

#endif
