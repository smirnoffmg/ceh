#ifndef ARP_DETECT_H
#define ARP_DETECT_H

#include <stdint.h>

#define MAX_BINDINGS 8

typedef struct {
    uint8_t ip[4];
    uint8_t mac[6];
    long    last_seen;
} binding_t;

typedef struct {
    binding_t bindings[MAX_BINDINGS];
    int count;
} arp_detector_t;

void arp_detector_init(arp_detector_t *d);
int arp_detector_observe(arp_detector_t *d, const uint8_t ip[4],
                          const uint8_t mac[6], long now, long window_sec);

#endif
