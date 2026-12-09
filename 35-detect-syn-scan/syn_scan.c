#include "syn_scan.h"
#include "../common/todo.h"

void syn_scan_init(syn_scan_detector_t *d) {
    (void)d;
    TODO();
}

int syn_scan_observe(syn_scan_detector_t *d, const uint8_t src_ip[4], uint16_t dst_port,
                     uint8_t tcp_flags, long now, long window_sec, int min_ports) {
    (void)d;
    (void)src_ip;
    (void)dst_port;
    (void)tcp_flags;
    (void)now;
    (void)window_sec;
    (void)min_ports;
    TODO();
}
