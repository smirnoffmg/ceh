#include "rogue_dhcp.h"
#include "../common/todo.h"

int dhcp_offer_server_id(const uint8_t *options, size_t len, uint8_t server_id[4]) {
    (void)options;
    (void)len;
    (void)server_id;
    TODO();
}

void rogue_dhcp_init(rogue_dhcp_detector_t *d) {
    (void)d;
    TODO();
}

int rogue_dhcp_observe_offer(rogue_dhcp_detector_t *d, const uint8_t server_id[4],
                             long now, long window_sec) {
    (void)d;
    (void)server_id;
    (void)now;
    (void)window_sec;
    TODO();
}
