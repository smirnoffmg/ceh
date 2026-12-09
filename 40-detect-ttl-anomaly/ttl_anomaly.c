#include "ttl_anomaly.h"
#include "../common/todo.h"

int ttl_initial_guess(uint8_t received_ttl) {
    (void)received_ttl;
    TODO();
}

void ttl_detector_init(ttl_detector_t *d) {
    (void)d;
    TODO();
}

int ttl_detector_observe(ttl_detector_t *d, const uint8_t src_ip[4], uint8_t received_ttl,
                         long now, long window_sec, int max_hop_delta) {
    (void)d;
    (void)src_ip;
    (void)received_ttl;
    (void)now;
    (void)window_sec;
    (void)max_hop_delta;
    TODO();
}
