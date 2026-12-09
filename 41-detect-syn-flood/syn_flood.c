#include "syn_flood.h"
#include "../common/todo.h"

void syn_flood_init(syn_flood_detector_t *d, long timeout_sec, int threshold) {
    (void)d;
    (void)timeout_sec;
    (void)threshold;
    TODO();
}

int syn_flood_observe_syn(syn_flood_detector_t *d, const uint8_t src_ip[4],
                          const uint8_t dst_ip[4], long now) {
    (void)d;
    (void)src_ip;
    (void)dst_ip;
    (void)now;
    TODO();
}

void syn_flood_observe_ack(syn_flood_detector_t *d, const uint8_t src_ip[4],
                           const uint8_t dst_ip[4], long now) {
    (void)d;
    (void)src_ip;
    (void)dst_ip;
    (void)now;
    TODO();
}

int syn_flood_half_open_for(const syn_flood_detector_t *d, const uint8_t dst_ip[4], long now) {
    (void)d;
    (void)dst_ip;
    (void)now;
    TODO();
}
