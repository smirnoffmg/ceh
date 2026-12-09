#ifndef IFACE_ADDR_ADAPTER_H
#define IFACE_ADDR_ADAPTER_H

#include <ifaddrs.h>
#include <stdint.h>

/* Граница системы: в проде enumerate = getifaddrs, release = freeifaddrs. */
typedef struct {
    int (*enumerate)(struct ifaddrs **ifap);
    void (*release)(struct ifaddrs *ifa);
} ifaddrs_api_t;

/* 0 — найден IPv4-адрес, *out_be в сетевом порядке байт; 1 — у интерфейса нет IPv4;
 * -1 — перечисление не удалось. */
int iface_ipv4_lookup(const ifaddrs_api_t *api, const char *ifname, uint32_t *out_be);

#endif
