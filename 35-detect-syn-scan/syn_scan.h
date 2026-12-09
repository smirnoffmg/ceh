#ifndef SYN_SCAN_H
#define SYN_SCAN_H

#include <stdint.h>

#define SYN_SCAN_MAX_SOURCES 8
#define SYN_SCAN_MAX_PORTS   64

#define TCP_FLAG_SYN 0x02
#define TCP_FLAG_ACK 0x10

typedef struct {
    uint8_t  src_ip[4];
    uint16_t ports[SYN_SCAN_MAX_PORTS];
    int      port_count;
    long     window_start;
} scan_source_t;

typedef struct {
    scan_source_t sources[SYN_SCAN_MAX_SOURCES];
    int count;
} syn_scan_detector_t;

void syn_scan_init(syn_scan_detector_t *d);
int syn_scan_observe(syn_scan_detector_t *d, const uint8_t src_ip[4], uint16_t dst_port,
                     uint8_t tcp_flags, long now, long window_sec, int min_ports);

#endif
