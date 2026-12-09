#include "ipv4_build.h"
#include "../common/todo.h"

/* Копия RFC 1071 из 05-build-checksum: задания не линкуются друг с другом. */
static uint16_t checksum16(const uint8_t *buf, size_t len) {
    (void)buf;
    (void)len;
    TODO();
}

void ipv4_build_header(uint8_t out[IPV4_HEADER_LEN],
                       const uint8_t src_ip[4], const uint8_t dst_ip[4],
                       uint8_t protocol, uint16_t payload_len,
                       uint8_t ttl, uint16_t ident) {
    (void)out;
    (void)src_ip;
    (void)dst_ip;
    (void)protocol;
    (void)payload_len;
    (void)ttl;
    (void)ident;
    (void)checksum16; /* подавить "unused function" до реализации */
    TODO();
}
