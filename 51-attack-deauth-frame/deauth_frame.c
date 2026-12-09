#include "deauth_frame.h"
#include "../common/todo.h"

int deauth_frame_build(const uint8_t ap_bssid[6], const uint8_t victim[6],
                       uint16_t reason, uint8_t *out, size_t cap) {
    (void)ap_bssid;
    (void)victim;
    (void)reason;
    (void)out;
    (void)cap;
    TODO();
}
