#include "syn_detect.h"
#include "../common/todo.h"

void syn_detector_init(syn_detector_t *d) {
    (void)d;
    TODO();
}

void syn_detector_observe_syn(syn_detector_t *d, const uint8_t src_ip[4], long now, long window_sec) {
    (void)d;
    (void)src_ip;
    (void)now;
    (void)window_sec;
    TODO();
}

void syn_detector_observe_completed(syn_detector_t *d, const uint8_t src_ip[4], long now, long window_sec) {
    (void)d;
    (void)src_ip;
    (void)now;
    (void)window_sec;
    TODO();
}

int syn_detector_is_scanning(const syn_detector_t *d, const uint8_t src_ip[4], int min_syn) {
    (void)d;
    (void)src_ip;
    (void)min_syn;
    TODO();
}
