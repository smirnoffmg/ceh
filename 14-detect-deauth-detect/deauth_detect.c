#include "deauth_detect.h"
#include "../common/todo.h"

int dot11_parse_mgmt(const uint8_t *buf, size_t len, dot11_mgmt_header_t *out) {
    (void)buf;
    (void)len;
    (void)out;
    TODO();
}

void deauth_detector_init(deauth_detector_t *d) {
    (void)d;
    TODO();
}

int deauth_detector_observe(deauth_detector_t *d, const uint8_t bssid[6],
                             long now, long window_sec, int threshold) {
    (void)d;
    (void)bssid;
    (void)now;
    (void)window_sec;
    (void)threshold;
    TODO();
}
