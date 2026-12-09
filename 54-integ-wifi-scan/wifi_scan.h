#ifndef WIFI_SCAN_H
#define WIFI_SCAN_H

#include <stdint.h>
#include <stddef.h>

#define WIFI_SSID_MAX 32
#define WIFI_TABLE_ROWS 32
#define WIFI_OUT_MAX 4096

typedef struct {
    uint16_t length;      /* it_len: смещение до 802.11-кадра */
    int fcs_present;      /* flags & 0x10: в конце кадра лежат 4 байта FCS */
    int has_dbm;          /* поле antenna signal найдено и прочитано */
    int8_t dbm;
} wifi_radiotap_t;

typedef struct {
    uint8_t bssid[6];
    uint8_t ssid_len;     /* 0 — скрытая сеть */
    char ssid[WIFI_SSID_MAX + 1];
    uint8_t channel;      /* 0 — DS Parameter Set в beacon не найден */
} wifi_beacon_t;

typedef struct {
    wifi_beacon_t beacon;
    int has_dbm;
    int8_t best_dbm;
    uint64_t last_seen;
} wifi_row_t;

typedef struct {
    wifi_row_t rows[WIFI_TABLE_ROWS];
    int count;
} wifi_table_t;

/* Seam'ы: граница с ОС и эфиром подменяется в тестах и на стенде. */

/* exec: argv с NULL в конце; возвращает 0 при успехе. */
typedef int (*wifi_exec_fn)(void *ctx, const char *const argv[]);

/* next_frame: 1 — получен радиотап-кадр (buf/len), 0 — конец, -1 — ошибка. */
typedef int (*wifi_next_frame_fn)(void *ctx, const uint8_t **buf, size_t *len, uint64_t *now);

/* out: получает готовый текст таблицы. */
typedef void (*wifi_out_fn)(void *ctx, const char *text);

typedef struct {
    void *exec_ctx;
    wifi_exec_fn exec;
    void *frames_ctx;
    wifi_next_frame_fn next_frame;
    void *out_ctx;
    wifi_out_fn out;
} wifi_io_t;

int wifi_radiotap_parse(const uint8_t *buf, size_t len, wifi_radiotap_t *out);
int wifi_beacon_parse(const uint8_t *buf, size_t len, wifi_beacon_t *out);
void wifi_table_init(wifi_table_t *t);
void wifi_table_observe(wifi_table_t *t, const wifi_beacon_t *b, const wifi_radiotap_t *rt, uint64_t now);
int wifi_table_format(const wifi_table_t *t, char *buf, size_t cap);
int wifi_scan_run(const wifi_io_t *io, const char *iface, wifi_table_t *t);

#endif
