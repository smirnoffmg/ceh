#ifndef UDP_BUILD_H
#define UDP_BUILD_H

#include <stdint.h>
#include <stddef.h>

#define UDP_HEADER_LEN 8

/* Пишет UDP-датаграмму (заголовок + данные) в out. Контрольная сумма считается
 * по псевдозаголовку IPv4. Возвращает 8 + payload_len или -1, если out_cap меньше. */
int udp_build_datagram(uint8_t *out, size_t out_cap,
                       const uint8_t src_ip[4], const uint8_t dst_ip[4],
                       uint16_t src_port, uint16_t dst_port,
                       const uint8_t *payload, size_t payload_len);

#endif
