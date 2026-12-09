#ifndef ROGUE_DHCP_SERVER_H
#define ROGUE_DHCP_SERVER_H

#include <stdint.h>
#include <stddef.h>

#define ROGUE_DHCP_OFFER_LEN 268

typedef struct {
    uint8_t  server_ip[4];
    uint8_t  client_mac[6];
    uint32_t xid;
    uint8_t  offered_ip[4];
    uint8_t  subnet_mask[4];
    uint8_t  router[4];
    uint32_t lease_sec;
} rogue_offer_t;

/* Собирает один DHCPOFFER в out: фиксированная часть (236 байт), magic cookie,
 * опции 53, 54, 51, 1, 3 и 255. Возвращает ROGUE_DHCP_OFFER_LEN или -1, если cap мал. */
int rogue_dhcp_build_offer(const rogue_offer_t *p, uint8_t *out, size_t cap);

#endif
