#include "wifi_scan.h"
#include "../common/todo.h"

int wifi_radiotap_parse(const uint8_t *buf, size_t len, wifi_radiotap_t *out) {
    (void)buf;
    (void)len;
    (void)out;
    TODO();
}

int wifi_beacon_parse(const uint8_t *buf, size_t len, wifi_beacon_t *out) {
    (void)buf;
    (void)len;
    (void)out;
    TODO();
}

void wifi_table_init(wifi_table_t *t) {
    (void)t;
    TODO();
}

void wifi_table_observe(wifi_table_t *t, const wifi_beacon_t *b, const wifi_radiotap_t *rt, uint64_t now) {
    (void)t;
    (void)b;
    (void)rt;
    (void)now;
    TODO();
}

int wifi_table_format(const wifi_table_t *t, char *buf, size_t cap) {
    (void)t;
    (void)buf;
    (void)cap;
    TODO();
}

int wifi_scan_run(const wifi_io_t *io, const char *iface, wifi_table_t *t) {
    (void)io;
    (void)iface;
    (void)t;
    TODO();
}
