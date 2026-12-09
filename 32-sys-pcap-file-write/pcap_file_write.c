#include "pcap_file_write.h"
#include "../common/todo.h"

int pcap_write_file_header(void *sink, write_fn write_bytes, uint32_t snaplen, uint32_t linktype) {
    (void)sink;
    (void)write_bytes;
    (void)snaplen;
    (void)linktype;
    TODO();
}

int pcap_write_record(void *sink, write_fn write_bytes, uint32_t ts_sec, uint32_t ts_usec,
                      const uint8_t *data, size_t len) {
    (void)sink;
    (void)write_bytes;
    (void)ts_sec;
    (void)ts_usec;
    (void)data;
    (void)len;
    TODO();
}
