#include "udp_build.h"
#include "../common/todo.h"

/* Копия RFC 1071 из 05-build-checksum: задания не линкуются друг с другом. */
static uint16_t checksum16(const uint8_t *buf, size_t len) {
    (void)buf;
    (void)len;
    TODO();
}

int udp_build_datagram(uint8_t *out, size_t out_cap,
                       const uint8_t src_ip[4], const uint8_t dst_ip[4],
                       uint16_t src_port, uint16_t dst_port,
                       const uint8_t *payload, size_t payload_len) {
    (void)out;
    (void)out_cap;
    (void)src_ip;
    (void)dst_ip;
    (void)src_port;
    (void)dst_port;
    (void)payload;
    (void)payload_len;
    (void)checksum16; /* подавить "unused function" до реализации */
    TODO();
}
