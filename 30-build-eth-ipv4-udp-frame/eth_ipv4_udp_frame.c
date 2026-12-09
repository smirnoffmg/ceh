#include "eth_ipv4_udp_frame.h"
#include "../common/todo.h"

/* Копия RFC 1071 из 05-build-checksum: задания не линкуются друг с другом. */
static uint16_t checksum16(const uint8_t *buf, size_t len) {
    (void)buf;
    (void)len;
    TODO();
}

int eth_ipv4_udp_frame_build(uint8_t *out, size_t out_cap,
                             const eth_ipv4_udp_spec_t *spec,
                             const uint8_t *payload, size_t payload_len) {
    (void)out;
    (void)out_cap;
    (void)spec;
    (void)payload;
    (void)payload_len;
    (void)checksum16; /* подавить "unused function" до реализации */
    TODO();
}
