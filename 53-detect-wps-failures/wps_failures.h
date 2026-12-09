#ifndef WPS_FAILURES_H
#define WPS_FAILURES_H

#include <stdint.h>

#define WPS_FAIL_MAX_SOURCES 8

typedef struct {
    uint8_t src[6];
    int     count;
    long    window_start;
} wps_fail_entry_t;

typedef struct {
    wps_fail_entry_t entries[WPS_FAIL_MAX_SOURCES];
    int count;
} wps_fail_detector_t;

void wps_fail_detector_init(wps_fail_detector_t *d);

/* Регистрирует один WSC_NACK от src в момент now. Возвращает 1, если в текущем
 * окне счётчик src достиг threshold; 0 — иначе; -1 — таблица полна (все
 * записи внутри окна). */
int wps_fail_observe_nack(wps_fail_detector_t *d, const uint8_t src[6],
                          long now, long window_sec, int threshold);

#endif
