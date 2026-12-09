#include "dup_ip.h"
#include "../common/todo.h"

void dup_ip_init(dup_ip_detector_t *d) {
    (void)d;
    TODO();
}

int dup_ip_observe(dup_ip_detector_t *d, const uint8_t sender_ip[4], const uint8_t sender_mac[6],
                   long now, long window_sec) {
    (void)d;
    (void)sender_ip;
    (void)sender_mac;
    (void)now;
    (void)window_sec;
    TODO();
}
