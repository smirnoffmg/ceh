#ifndef ARP_CONFLICT_H
#define ARP_CONFLICT_H

#include <stdint.h>
#include <stddef.h>

#define ARP_CONFLICT_LEN 28

/* Собирает ARP-объявление (ARP Announcement, RFC 5227): запрос, у которого
 * sender IP и target IP равны victim_ip, sender MAC — own_mac. Возвращает
 * ARP_CONFLICT_LEN или -1, если cap мал. */
int arp_conflict_build(const uint8_t own_mac[6], const uint8_t victim_ip[4],
                       uint8_t *out, size_t cap);

#endif
