#include "pcap_file_write.h"
#include "../common/test.h"

/* Память вместо диска: write_fn — граница I/O, в тестах копит байты в буфере. */
typedef struct {
    uint8_t buf[256];
    size_t len;
} mem_sink_t;

static int mem_write(void *sink, const uint8_t *bytes, size_t n) {
    mem_sink_t *s = (mem_sink_t *)sink;
    if (s->len + n > sizeof s->buf) {
        return -1;
    }
    memcpy(s->buf + s->len, bytes, n);
    s->len += n;
    return 0;
}

/* Эталон: little-endian, микросекунды, snaplen 65535, linktype 1;
 * запись ts 1700000000.123456, incl_len = orig_len = 4, данные de ad be ef.
 * Посчитан отдельным скриптом python3 -I, не выведен вручную. */
static const uint8_t kWantFile[] = {
    0xd4, 0xc3, 0xb2, 0xa1, 0x02, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0xff, 0xff, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
    0x00, 0xf1, 0x53, 0x65, 0x40, 0xe2, 0x01, 0x00, 0x04, 0x00, 0x00, 0x00,
    0x04, 0x00, 0x00, 0x00, 0xde, 0xad, 0xbe, 0xef,
};

static void TestWritesHeaderAndRecordByteExact(void) {
    mem_sink_t sink = {{0}, 0};
    const uint8_t data[] = {0xde, 0xad, 0xbe, 0xef};

    CHECK_EQ_INT(pcap_write_file_header(&sink, mem_write, 65535, 1), 0);
    CHECK_EQ_INT(pcap_write_record(&sink, mem_write, 1700000000, 123456, data, sizeof data), 0);

    CHECK_EQ_INT(sink.len, sizeof kWantFile);
    CHECK_EQ_MEM(sink.buf, kWantFile, sizeof kWantFile);
}

int main(void) {
    RUN(TestWritesHeaderAndRecordByteExact);
    return TEST_MAIN_RESULT();
}
