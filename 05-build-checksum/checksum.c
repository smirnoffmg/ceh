#include "checksum.h"
#include "../common/todo.h"

uint16_t checksum16(const uint8_t *buf, size_t len)
{
    uint32_t sum = 0;

    for (size_t i = 0; i < len; i++)
        sum += (i % 2 == 0) ? (uint32_t)buf[i] << 8 : buf[i];

    while (sum >> 16)
        sum = (sum & 0xffff) + (sum >> 16);

    return ~sum & 0xffff;
}
