#ifndef ICMP_FLOOD_H
#define ICMP_FLOOD_H

#include <stdint.h>

#define ICMP_FLOOD_MAX_SOURCES 8
#define ICMP_TYPE_ECHO_REQUEST 8

typedef struct {
    uint8_t src_ip[4];
    int     count;
    long    window_start;
} icmp_source_t;

typedef struct {
    icmp_source_t sources[ICMP_FLOOD_MAX_SOURCES];
    int count;
} icmp_flood_detector_t;

void icmp_flood_init(icmp_flood_detector_t *d);
int icmp_flood_observe(icmp_flood_detector_t *d, const uint8_t src_ip[4], uint8_t icmp_type,
                       long now, long window_sec, int threshold);

#endif
