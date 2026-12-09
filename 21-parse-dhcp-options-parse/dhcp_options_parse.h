#ifndef DHCP_OPTIONS_PARSE_H
#define DHCP_OPTIONS_PARSE_H

#include <stdint.h>
#include <stddef.h>

#define DHCP_MAGIC_COOKIE_LEN 4

typedef struct {
    uint8_t  message_type;
    uint8_t  server_id[4];
    uint8_t  requested_ip[4];
    uint32_t lease_time;
} dhcp_options_t;

int dhcp_options_parse(const uint8_t *buf, size_t len, dhcp_options_t *out);

#endif
