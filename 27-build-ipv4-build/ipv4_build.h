#ifndef IPV4_BUILD_H
#define IPV4_BUILD_H

#include <stdint.h>

#define IPV4_HEADER_LEN 20

/* Заголовок IPv4 без опций (IHL = 5), flags = 0, fragment offset = 0.
 * total_length = 20 + payload_len; payload_len не должен превышать 65515. */
void ipv4_build_header(uint8_t out[IPV4_HEADER_LEN],
                       const uint8_t src_ip[4], const uint8_t dst_ip[4],
                       uint8_t protocol, uint16_t payload_len,
                       uint8_t ttl, uint16_t ident);

#endif
