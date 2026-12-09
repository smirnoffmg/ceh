#ifndef DOT11_DATA_PARSE_H
#define DOT11_DATA_PARSE_H

#include <stdint.h>
#include <stddef.h>

typedef struct {
    uint8_t to_ds;
    uint8_t from_ds;
    uint8_t is_qos;
    uint8_t addr1[6];
    uint8_t addr2[6];
    uint8_t addr3[6];
    uint8_t addr4[6];  /* значимо только при to_ds && from_ds */
    uint16_t seq_ctrl;
} dot11_data_header_t;

/* Возвращает длину заголовка в байтах (смещение до тела) или -1. */
int dot11_parse_data(const uint8_t *buf, size_t len, dot11_data_header_t *out);

#endif
