#ifndef PASSIVE_INVENTORY_H
#define PASSIVE_INVENTORY_H

#include <stdint.h>
#include <stddef.h>

#define INVENTORY_ROWS 16
#define INVENTORY_NAME_MAX 64

typedef struct {
    uint8_t mac[6];
    uint8_t ip[4];
    int has_ip;
    char hostname[INVENTORY_NAME_MAX];
} inventory_row_t;

typedef struct {
    inventory_row_t rows[INVENTORY_ROWS];
    int count;
} inventory_t;

void inventory_init(inventory_t *inv);
int inventory_observe_arp(inventory_t *inv, const uint8_t ip[4], const uint8_t mac[6]);
int inventory_observe_dhcp(inventory_t *inv, const uint8_t *payload, size_t len);

#endif
