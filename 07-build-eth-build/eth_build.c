#include "eth_build.h"
#include "../common/todo.h"
#include <string.h>

int eth_build_frame(uint8_t *out, size_t out_cap,
                    const uint8_t dst_mac[6], const uint8_t src_mac[6],
                    uint16_t ethertype,
                    const uint8_t *payload, size_t payload_len)

{

    if (out_cap < payload_len + 14)
    {
        return -1;
    }

    memcpy(out, dst_mac, 6);
    memcpy(out + 6, src_mac, 6);

    out[12] = ethertype >> 8;
    out[13] = ethertype & 0xff;

    memcpy(out + 14, payload, payload_len);

    return payload_len + 14;
}
