#include "arp_parse.h"
#include "../common/todo.h"

int arp_parse(const uint8_t *buf, size_t len, arp_packet_t *out) {
    (void)buf;
    (void)len;
    (void)out;
    TODO();
}

int arp_is_gratuitous(const arp_packet_t *pkt) {
    (void)pkt;
    TODO();
}
