#include "tcp_parse.h"
#include "../common/todo.h"

static uint16_t be16(const uint8_t *buf, size_t start)
{
    return (uint16_t)((buf[start] << 8) | buf[start + 1]);
}

static uint32_t be32(const uint8_t *buf, size_t start)
{
    return (uint32_t)(((uint32_t)buf[start] << 24) | ((uint32_t)buf[start + 1] << 16) | ((uint32_t)buf[start + 2] << 8) | (uint32_t)buf[start + 3]);
}

int tcp_parse(const uint8_t *buf, size_t len, tcp_header_t *out)
{
    if (len < 20)
    {
        return -1;
    }

    out->src_port = be16(buf, 0);
    out->dst_port = be16(buf, 2);

    out->seq = be32(buf, 4);
    out->ack = be32(buf, 8);

    out->data_offset = buf[12] >> 4;

    out->flag_fin = (buf[13] & 0x01) != 0;
    out->flag_syn = (buf[13] & 0x02) != 0;
    out->flag_rst = (buf[13] & 0x04) != 0;
    out->flag_psh = (buf[13] & 0x08) != 0;
    out->flag_ack = (buf[13] & 0x10) != 0;
    out->flag_urg = (buf[13] & 0x20) != 0;

    out->window = be16(buf, 14);

    return 0;
}
