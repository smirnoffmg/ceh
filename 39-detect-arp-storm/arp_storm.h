#ifndef ARP_STORM_H
#define ARP_STORM_H

#define ARP_STORM_CAP 256

typedef struct {
    long stamps[ARP_STORM_CAP];
    int  head;
    int  count;
} arp_storm_detector_t;

void arp_storm_init(arp_storm_detector_t *d);
int arp_storm_observe(arp_storm_detector_t *d, long now, long window_sec, int threshold);

#endif
