#ifndef PCAP_FILE_WRITE_H
#define PCAP_FILE_WRITE_H

#include <stdint.h>
#include <stddef.h>

/* Возвращает 0 при успехе, -1 при ошибке записи. */
typedef int (*write_fn)(void *sink, const uint8_t *bytes, size_t n);

int pcap_write_file_header(void *sink, write_fn write_bytes, uint32_t snaplen, uint32_t linktype);

int pcap_write_record(void *sink, write_fn write_bytes, uint32_t ts_sec, uint32_t ts_usec,
                      const uint8_t *data, size_t len);

#endif
