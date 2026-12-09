#include "passive_inventory.h"
#include "../common/todo.h"

void inventory_init(inventory_t *inv) {
    (void)inv;
    TODO();
}

int inventory_observe_arp(inventory_t *inv, const uint8_t ip[4], const uint8_t mac[6]) {
    (void)inv;
    (void)ip;
    (void)mac;
    TODO();
}

int inventory_observe_dhcp(inventory_t *inv, const uint8_t *payload, size_t len) {
    (void)inv;
    (void)payload;
    (void)len;
    TODO();
}
