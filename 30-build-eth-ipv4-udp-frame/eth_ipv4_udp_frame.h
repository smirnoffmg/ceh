#ifndef ETH_IPV4_UDP_FRAME_H
#define ETH_IPV4_UDP_FRAME_H

#include <stdint.h>
#include <stddef.h>

typedef struct {
    uint8_t  dst_mac[6];
    uint8_t  src_mac[6];
    uint8_t  src_ip[4];
    uint8_t  dst_ip[4];
    uint16_t src_port;
    uint16_t dst_port;
    uint16_t ip_ident;
} eth_ipv4_udp_spec_t;

/* Собирает кадр Ethernet II (EtherType 0x0800) → IPv4 (ihl=5, ttl=64, protocol=17) →
 * UDP. Возвращает длину кадра или -1, если out_cap меньше. Без FCS. */
int eth_ipv4_udp_frame_build(uint8_t *out, size_t out_cap,
                             const eth_ipv4_udp_spec_t *spec,
                             const uint8_t *payload, size_t payload_len);

#endif
