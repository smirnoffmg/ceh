#ifndef VLAN_PARSE_H
#define VLAN_PARSE_H

#include <stdint.h>
#include <stddef.h>

#define ETHERTYPE_VLAN       0x8100
#define VLAN_FRAME_HEADER_LEN 18

typedef struct {
    uint8_t  dst_mac[6];
    uint8_t  src_mac[6];
    uint8_t  pcp;
    uint8_t  dei;
    uint16_t vid;
    uint16_t inner_ethertype;
} vlan_frame_t;

int vlan_parse(const uint8_t *buf, size_t len, vlan_frame_t *out);

#endif
