#include "dns_race.h"
#include "../common/todo.h"

void dns_race_init(dns_race_detector_t *d) {
    (void)d;
    TODO();
}

int dns_race_observe_response(dns_race_detector_t *d, uint16_t txid, const char *qname,
                              const uint8_t addr[4], long now, long window_sec) {
    (void)d;
    (void)txid;
    (void)qname;
    (void)addr;
    (void)now;
    (void)window_sec;
    TODO();
}
