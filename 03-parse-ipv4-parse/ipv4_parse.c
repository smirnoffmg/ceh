#include "ipv4_parse.h"
#include "../common/todo.h"
#include <stdio.h>
#include <strings.h>

int ipv4_parse(const uint8_t *buf, size_t len, ipv4_header_t *out)
{
    uint8_t ihl = buf[0] & 0x0F;

    if (ihl != 5 || ihl * 4 > len)
    {
        return -1;
    }

    out->ihl = ihl;
    out->ttl = buf[8];
    out->protocol = buf[9];
    out->total_length = (uint16_t)((buf[2] << 8) | buf[3]);
    out->checksum = (uint16_t)((buf[10] << 8) | buf[11]);

    memcpy(out->src_ip, buf + 12, 4);
    memcpy(out->dst_ip, buf + 16, 4);

    return 0;
}

int ipv4_checksum_valid(const uint8_t *buf, size_t len)
{
    uint8_t ihl = buf[0] & 0x0F;

    if (ihl != 5 || ihl * 4 > len)
    {
        return -1;
    }

    uint32_t sum = 0;

    for (int i = 0; i < ihl * 2; i++)
    {
        uint16_t word = (buf[2 * i] << 8) | buf[2 * i + 1];
        sum += word;
    }

    while (sum >> 16)
    {
        sum = (sum & 0xffff) + (sum >> 16);
    }

    return (uint16_t)~sum == 0;
}
