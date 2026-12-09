#ifndef TCP_SYN_BUILD_H
#define TCP_SYN_BUILD_H

#include <stdint.h>
#include <stddef.h>

#define TCP_SYN_PACKET_LEN 40 /* 20 IP + 20 TCP, без опций */

int tcp_build_syn(uint8_t out[TCP_SYN_PACKET_LEN], size_t out_cap,
                   const uint8_t src_ip[4], const uint8_t dst_ip[4],
                   uint16_t src_port, uint16_t dst_port, uint32_t seq);

#endif
