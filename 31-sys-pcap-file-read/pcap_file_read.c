#include "pcap_file_read.h"
#include "../common/todo.h"

int pcap_read_file_header(void *source, read_exact_fn read_fn, pcap_file_header_t *out) {
    (void)source;
    (void)read_fn;
    (void)out;
    TODO();
}

int pcap_read_record(void *source, read_exact_fn read_fn, const pcap_file_header_t *fh,
                     pcap_record_header_t *rec, uint8_t *data, size_t data_cap) {
    (void)source;
    (void)read_fn;
    (void)fh;
    (void)rec;
    (void)data;
    (void)data_cap;
    TODO();
}
