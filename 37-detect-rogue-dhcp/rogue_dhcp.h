#ifndef ROGUE_DHCP_H
#define ROGUE_DHCP_H

#include <stdint.h>
#include <stddef.h>

#define DHCP_OPT_MESSAGE_TYPE 53
#define DHCP_OPT_SERVER_ID    54
#define DHCP_MSG_OFFER        2
#define ROGUE_DHCP_MAX_SERVERS 8

typedef struct {
    uint8_t server_id[4];
    long    last_seen;
} dhcp_server_t;

typedef struct {
    dhcp_server_t servers[ROGUE_DHCP_MAX_SERVERS];
    int count;
} rogue_dhcp_detector_t;

int dhcp_offer_server_id(const uint8_t *options, size_t len, uint8_t server_id[4]);
void rogue_dhcp_init(rogue_dhcp_detector_t *d);
int rogue_dhcp_observe_offer(rogue_dhcp_detector_t *d, const uint8_t server_id[4],
                             long now, long window_sec);

#endif
