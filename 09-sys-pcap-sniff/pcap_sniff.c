#include "pcap_sniff.h"
#include "../common/todo.h"

int sniff_n(void *source, pcap_next_fn next_fn, int n, packet_cb cb, void *ctx) {
    (void)source;
    (void)next_fn;
    (void)n;
    (void)cb;
    (void)ctx;
    TODO();
}
