#include "dns_spoof_response.h"
#include "../common/todo.h"

int dns_spoof_build_a_response(const uint8_t *query, size_t query_len,
                               const uint8_t addr[4], uint32_t ttl,
                               uint8_t *out, size_t cap) {
    (void)query;
    (void)query_len;
    (void)addr;
    (void)ttl;
    (void)out;
    (void)cap;
    TODO();
}
