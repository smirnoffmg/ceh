#ifndef DUP_IP_H
#define DUP_IP_H

#include <stdint.h>

#define DUP_IP_MAX_ADDRS 8

typedef struct {
    uint8_t ip[4];
    uint8_t mac[6];
    long    last_seen;
} ip_binding_t;

typedef struct {
    ip_binding_t bindings[DUP_IP_MAX_ADDRS];
    int count;
} dup_ip_detector_t;

void dup_ip_init(dup_ip_detector_t *d);
int dup_ip_observe(dup_ip_detector_t *d, const uint8_t sender_ip[4], const uint8_t sender_mac[6],
                   long now, long window_sec);

#endif
