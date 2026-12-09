#ifndef PCAP_SNIFF_H
#define PCAP_SNIFF_H

#include <stdint.h>
#include <stddef.h>

typedef int (*pcap_next_fn)(void *source, const uint8_t **data, size_t *len);
typedef void (*packet_cb)(const uint8_t *data, size_t len, void *ctx);

int sniff_n(void *source, pcap_next_fn next_fn, int n, packet_cb cb, void *ctx);

#endif
