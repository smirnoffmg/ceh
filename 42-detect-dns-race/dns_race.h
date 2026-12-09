#ifndef DNS_RACE_H
#define DNS_RACE_H

#include <stdint.h>

#define DNS_RACE_MAX_QUERIES 8
#define DNS_RACE_NAME_MAX    255

typedef struct {
    uint16_t txid;
    char     qname[DNS_RACE_NAME_MAX + 1];
    uint8_t  addr[4];
    long     seen;
    int      used;
} dns_answer_t;

typedef struct {
    dns_answer_t answers[DNS_RACE_MAX_QUERIES];
} dns_race_detector_t;

void dns_race_init(dns_race_detector_t *d);
int dns_race_observe_response(dns_race_detector_t *d, uint16_t txid, const char *qname,
                              const uint8_t addr[4], long now, long window_sec);

#endif
