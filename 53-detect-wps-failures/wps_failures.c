#include "wps_failures.h"
#include "../common/todo.h"

void wps_fail_detector_init(wps_fail_detector_t *d) {
    (void)d;
    TODO();
}

int wps_fail_observe_nack(wps_fail_detector_t *d, const uint8_t src[6],
                          long now, long window_sec, int threshold) {
    (void)d;
    (void)src;
    (void)now;
    (void)window_sec;
    (void)threshold;
    TODO();
}
