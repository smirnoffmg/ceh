#ifndef DEAUTH_DETECT_H
#define DEAUTH_DETECT_H

#include <stdint.h>
#include <stddef.h>

#define DOT11_SUBTYPE_DEAUTH 0x0C
#define MAX_BSSIDS 8

typedef struct {
    uint8_t  type;
    uint8_t  subtype;
    uint8_t  addr1[6];
    uint8_t  addr2[6];
    uint8_t  addr3[6];
    uint16_t reason_code;
} dot11_mgmt_header_t;

int dot11_parse_mgmt(const uint8_t *buf, size_t len, dot11_mgmt_header_t *out);

typedef struct {
    uint8_t bssid[6];
    int     count;
    long    window_start;
} deauth_entry_t;

typedef struct {
    deauth_entry_t entries[MAX_BSSIDS];
    int count;
} deauth_detector_t;

void deauth_detector_init(deauth_detector_t *d);
int deauth_detector_observe(deauth_detector_t *d, const uint8_t bssid[6],
                             long now, long window_sec, int threshold);

#endif
