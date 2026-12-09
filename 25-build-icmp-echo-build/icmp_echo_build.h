#ifndef ICMP_ECHO_BUILD_H
#define ICMP_ECHO_BUILD_H

#include <stdint.h>
#include <stddef.h>

#define ICMP_ECHO_HEADER_LEN 8

/* Пишет ICMP Echo Request (type 8, code 0) в out. Возвращает длину сообщения
 * (8 + payload_len) или -1, если out_cap меньше. */
int icmp_build_echo_request(uint8_t *out, size_t out_cap,
                            uint16_t ident, uint16_t seq,
                            const uint8_t *payload, size_t payload_len);

#endif
