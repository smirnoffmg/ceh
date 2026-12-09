#ifndef ETH_PARSE_H
#define ETH_PARSE_H

#include <stdint.h>
#include <stddef.h>

#define ETH_HEADER_LEN 14
#define ETHERTYPE_IPV4 0x0800
#define ETHERTYPE_ARP  0x0806

typedef struct {
    uint8_t  dst_mac[6];
    uint8_t  src_mac[6];
    uint16_t ethertype;
} eth_header_t;

/* Возвращает 0 и заполняет out при len >= ETH_HEADER_LEN, иначе -1. */
int eth_parse(const uint8_t *buf, size_t len, eth_header_t *out);

#endif
