#ifndef SYN_FLOOD_H
#define SYN_FLOOD_H

#include <stdint.h>

#define SYN_FLOOD_TABLE 32

typedef struct {
    uint8_t src_ip[4];
    uint8_t dst_ip[4];
    long    created;
} half_open_t;

typedef struct {
    half_open_t entries[SYN_FLOOD_TABLE];
    int  count;
    long timeout_sec;
    int  threshold;
    long evicted;
} syn_flood_detector_t;

void syn_flood_init(syn_flood_detector_t *d, long timeout_sec, int threshold);
int syn_flood_observe_syn(syn_flood_detector_t *d, const uint8_t src_ip[4],
                          const uint8_t dst_ip[4], long now);
void syn_flood_observe_ack(syn_flood_detector_t *d, const uint8_t src_ip[4],
                           const uint8_t dst_ip[4], long now);
int syn_flood_half_open_for(const syn_flood_detector_t *d, const uint8_t dst_ip[4], long now);

#endif
