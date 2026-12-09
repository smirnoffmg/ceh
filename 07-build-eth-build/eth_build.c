#include "eth_build.h"
#include "../common/todo.h"

int eth_build_frame(uint8_t *out, size_t out_cap,
                     const uint8_t dst_mac[6], const uint8_t src_mac[6],
                     uint16_t ethertype,
                     const uint8_t *payload, size_t payload_len) {
    (void)out;
    (void)out_cap;
    (void)dst_mac;
    (void)src_mac;
    (void)ethertype;
    (void)payload;
    (void)payload_len;
    TODO();
}
