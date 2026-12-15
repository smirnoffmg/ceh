#include "arp_build.h"
#include "../common/todo.h"
#include <string.h>

int arp_build_reply(arp_outbuf_t *out,
                    const uint8_t sender_ha[6], const uint8_t sender_ip[4],
                    const uint8_t target_ha[6], const uint8_t target_ip[4])
{
    if (out->cap < ARP_PACKET_LEN)
    {
        return -1;
    }

    out->data[0] = 0x00;
    out->data[1] = 0x01;
    out->data[2] = 0x08;
    out->data[3] = 0x00;

    out->data[4] = 6;
    out->data[5] = 4;
    out->data[6] = 0x00;
    out->data[7] = 0x02;

    memcpy(out->data + 8, sender_ha, 6);
    memcpy(out->data + 14, sender_ip, 4);
    memcpy(out->data + 18, target_ha, 6);
    memcpy(out->data + 24, target_ip, 4);

    out->len = 28;

    return 0;
}
