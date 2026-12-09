#include "icmp_echo_build.h"
#include "../common/todo.h"

/* Копия RFC 1071 из 05-build-checksum: задания не линкуются друг с другом. */
static uint16_t checksum16(const uint8_t *buf, size_t len) {
    (void)buf;
    (void)len;
    TODO();
}

int icmp_build_echo_request(uint8_t *out, size_t out_cap,
                            uint16_t ident, uint16_t seq,
                            const uint8_t *payload, size_t payload_len) {
    (void)out;
    (void)out_cap;
    (void)ident;
    (void)seq;
    (void)payload;
    (void)payload_len;
    (void)checksum16; /* подавить "unused function" до реализации */
    TODO();
}
