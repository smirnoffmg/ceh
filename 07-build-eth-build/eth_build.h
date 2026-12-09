#ifndef ETH_BUILD_H
#define ETH_BUILD_H

#include <stdint.h>
#include <stddef.h>

#define ETH_HEADER_LEN 14

int eth_build_frame(uint8_t *out, size_t out_cap,
                     const uint8_t dst_mac[6], const uint8_t src_mac[6],
                     uint16_t ethertype,
                     const uint8_t *payload, size_t payload_len);

#endif
