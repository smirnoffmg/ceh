#include "tcp_syn_build.h"
#include "../common/todo.h"

/* Тот же алгоритм (RFC 1071), что и в задаче 05 — реализован здесь заново
 * намеренно, а не вызовом через межпапочную зависимость: три похожих строки
 * лучше, чем преждевременная связь между независимыми задачами. */
static uint16_t checksum16(const uint8_t *buf, size_t len) {
    (void)buf;
    (void)len;
    TODO();
}

int tcp_build_syn(uint8_t out[TCP_SYN_PACKET_LEN], size_t out_cap,
                   const uint8_t src_ip[4], const uint8_t dst_ip[4],
                   uint16_t src_port, uint16_t dst_port, uint32_t seq) {
    (void)out;
    (void)out_cap;
    (void)src_ip;
    (void)dst_ip;
    (void)src_port;
    (void)dst_port;
    (void)seq;
    (void)checksum16; /* подавить "unused function" до реализации */
    TODO();
}
