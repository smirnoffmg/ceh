#ifndef WPS_TLV_H
#define WPS_TLV_H

#include <stddef.h>
#include <stdint.h>

#define WPS_TLV_HEADER_LEN 4

typedef struct {
    uint16_t type;
    uint16_t length;
    size_t   value_offset;
} wps_tlv_t;

/* Разбирает один атрибут, начинающийся в offset. 0 — успех; -1, если
 * заголовок (4 байта) или значение (length байт) не умещаются в len. */
int wps_tlv_parse_at(const uint8_t *buf, size_t len, size_t offset, wps_tlv_t *out);

#endif
