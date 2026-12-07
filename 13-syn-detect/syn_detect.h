#ifndef SYN_DETECT_H
#define SYN_DETECT_H

#include <stdint.h>

#define MAX_SOURCES 8

typedef struct {
    uint8_t src_ip[4];
    int     syn_count;
    int     completed_count;
    long    window_start;
} syn_source_t;

typedef struct {
    syn_source_t sources[MAX_SOURCES];
    int count;
} syn_detector_t;

void syn_detector_init(syn_detector_t *d);
void syn_detector_observe_syn(syn_detector_t *d, const uint8_t src_ip[4], long now, long window_sec);
void syn_detector_observe_completed(syn_detector_t *d, const uint8_t src_ip[4], long now, long window_sec);
int syn_detector_is_scanning(const syn_detector_t *d, const uint8_t src_ip[4], int min_syn);

#endif
