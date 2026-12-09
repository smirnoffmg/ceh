#ifndef TTL_ANOMALY_H
#define TTL_ANOMALY_H

#include <stdint.h>

#define TTL_MAX_SOURCES 8

typedef struct {
    uint8_t src_ip[4];
    int     hops;
    long    last_seen;
} ttl_source_t;

typedef struct {
    ttl_source_t sources[TTL_MAX_SOURCES];
    int count;
} ttl_detector_t;

int ttl_initial_guess(uint8_t received_ttl);
void ttl_detector_init(ttl_detector_t *d);
int ttl_detector_observe(ttl_detector_t *d, const uint8_t src_ip[4], uint8_t received_ttl,
                         long now, long window_sec, int max_hop_delta);

#endif
