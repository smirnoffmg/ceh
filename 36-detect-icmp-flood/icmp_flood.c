#include "icmp_flood.h"
#include "../common/todo.h"

void icmp_flood_init(icmp_flood_detector_t *d) {
    (void)d;
    TODO();
}

int icmp_flood_observe(icmp_flood_detector_t *d, const uint8_t src_ip[4], uint8_t icmp_type,
                       long now, long window_sec, int threshold) {
    (void)d;
    (void)src_ip;
    (void)icmp_type;
    (void)now;
    (void)window_sec;
    (void)threshold;
    TODO();
}
