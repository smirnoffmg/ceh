#include "pcap_file_read.h"
#include "../common/test.h"

/* Память вместо диска: read_fn — граница I/O, в тестах читает из буфера. */
typedef struct {
    const uint8_t *buf;
    size_t len;
    size_t pos;
} mem_source_t;

static int mem_read(void *source, uint8_t *buf, size_t n) {
    mem_source_t *s = (mem_source_t *)source;
    size_t left = s->len - s->pos;
    if (left == 0) {
        return 0;
    }
    if (left < n) {
        return -1;
    }
    memcpy(buf, s->buf + s->pos, n);
    s->pos += n;
    return 1;
}

/* Little-endian, микросекунды, linktype 1 (Ethernet); запись: ts 1700000000.123456,
 * incl_len 4, orig_len 60, данные de ad be ef. Эталон — python3 -I, отдельный скрипт. */
static const uint8_t kLEFile[] = {
    0xd4, 0xc3, 0xb2, 0xa1, 0x02, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0xff, 0xff, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
    0x00, 0xf1, 0x53, 0x65, 0x40, 0xe2, 0x01, 0x00, 0x04, 0x00, 0x00, 0x00,
    0x3c, 0x00, 0x00, 0x00, 0xde, 0xad, 0xbe, 0xef,
};

static void TestReadsFileHeaderAndRecord(void) {
    mem_source_t src = {kLEFile, sizeof kLEFile, 0};
    pcap_file_header_t fh;
    pcap_record_header_t rec;
    uint8_t data[64];

    CHECK_EQ_INT(pcap_read_file_header(&src, mem_read, &fh), 0);
    CHECK_EQ_INT(fh.big_endian, 0);
    CHECK_EQ_INT(fh.nanosecond, 0);
    CHECK_EQ_INT(fh.version_major, 2);
    CHECK_EQ_INT(fh.version_minor, 4);
    CHECK_EQ_INT(fh.snaplen, 65535);
    CHECK_EQ_INT(fh.linktype, 1);

    CHECK_EQ_INT(pcap_read_record(&src, mem_read, &fh, &rec, data, sizeof data), 1);
    CHECK_EQ_INT(rec.ts_sec, 1700000000);
    CHECK_EQ_INT(rec.ts_frac, 123456);
    CHECK_EQ_INT(rec.incl_len, 4);
    CHECK_EQ_INT(rec.orig_len, 60);
    CHECK_EQ_MEM(data, "\xde\xad\xbe\xef", 4);

    CHECK_EQ_INT(pcap_read_record(&src, mem_read, &fh, &rec, data, sizeof data), 0);
}

int main(void) {
    RUN(TestReadsFileHeaderAndRecord);
    return TEST_MAIN_RESULT();
}
