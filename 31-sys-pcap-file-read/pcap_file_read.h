#ifndef PCAP_FILE_READ_H
#define PCAP_FILE_READ_H

#include <stdint.h>
#include <stddef.h>

typedef struct {
    int big_endian;
    int nanosecond;
    uint16_t version_major;
    uint16_t version_minor;
    uint32_t snaplen;
    uint32_t linktype;
} pcap_file_header_t;

typedef struct {
    uint32_t ts_sec;
    uint32_t ts_frac;
    uint32_t incl_len;
    uint32_t orig_len;
} pcap_record_header_t;

/* Возвращает 1, если прочитано ровно n байт; 0, если данных не осталось совсем;
 * -1 при ошибке или короткой порции. */
typedef int (*read_exact_fn)(void *source, uint8_t *buf, size_t n);

int pcap_read_file_header(void *source, read_exact_fn read_fn, pcap_file_header_t *out);

/* 1 — запись прочитана, 0 — чистый конец файла между записями, -1 — ошибка. */
int pcap_read_record(void *source, read_exact_fn read_fn, const pcap_file_header_t *fh,
                     pcap_record_header_t *rec, uint8_t *data, size_t data_cap);

#endif
