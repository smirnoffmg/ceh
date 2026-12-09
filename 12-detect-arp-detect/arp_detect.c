#include "arp_detect.h"
#include "../common/todo.h"

void arp_detector_init(arp_detector_t *d) {
    (void)d;
    TODO();
}

int arp_detector_observe(arp_detector_t *d, const uint8_t ip[4],
                          const uint8_t mac[6], long now, long window_sec) {
    (void)d;
    (void)ip;
    (void)mac;
    (void)now;
    (void)window_sec;
    TODO();
}
