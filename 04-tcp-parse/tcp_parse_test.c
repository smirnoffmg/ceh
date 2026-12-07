#include "tcp_parse.h"
#include "../common/test.h"

/* 20-байтный TCP-заголовок без опций: src=54321, dst=80, seq=1, ack=0,
 * data_offset=5, флаги задаются байтом 13 (CWR ECE URG ACK PSH RST SYN FIN). */
static void build(uint8_t *buf, uint16_t src, uint16_t dst, uint8_t flags) {
    buf[0] = src >> 8; buf[1] = src & 0xff;
    buf[2] = dst >> 8; buf[3] = dst & 0xff;
    buf[4] = 0; buf[5] = 0; buf[6] = 0; buf[7] = 1;   /* seq = 1 */
    buf[8] = buf[9] = buf[10] = buf[11] = 0;          /* ack = 0 */
    buf[12] = 5 << 4;                                 /* data_offset = 5, no options */
    buf[13] = flags;
    buf[14] = 0x20; buf[15] = 0x00;                   /* window */
    buf[16] = buf[17] = buf[18] = buf[19] = 0;        /* checksum + urgent ptr */
}

#define FLAG_FIN 0x01
#define FLAG_SYN 0x02
#define FLAG_RST 0x04
#define FLAG_PSH 0x08
#define FLAG_ACK 0x10
#define FLAG_URG 0x20

static void TestPureSyn(void) {
    uint8_t buf[20];
    build(buf, 54321, 80, FLAG_SYN);
    tcp_header_t h;
    CHECK_EQ_INT(tcp_parse(buf, sizeof buf, &h), 0);
    CHECK_EQ_INT(h.src_port, 54321);
    CHECK_EQ_INT(h.dst_port, 80);
    CHECK_EQ_INT(h.seq, 1);
    CHECK_EQ_INT(h.data_offset, 5);
    CHECK(h.flag_syn && !h.flag_ack && !h.flag_fin && !h.flag_rst && !h.flag_psh && !h.flag_urg);
}

static void TestSynAck(void) {
    uint8_t buf[20];
    build(buf, 80, 54321, FLAG_SYN | FLAG_ACK);
    tcp_header_t h;
    CHECK_EQ_INT(tcp_parse(buf, sizeof buf, &h), 0);
    CHECK(h.flag_syn && h.flag_ack);
    CHECK(!h.flag_fin && !h.flag_rst && !h.flag_psh && !h.flag_urg);
}

static void TestXmasScan(void) {
    uint8_t buf[20];
    build(buf, 54321, 22, FLAG_FIN | FLAG_PSH | FLAG_URG);
    tcp_header_t h;
    CHECK_EQ_INT(tcp_parse(buf, sizeof buf, &h), 0);
    CHECK(h.flag_fin && h.flag_psh && h.flag_urg);
    CHECK(!h.flag_syn && !h.flag_ack && !h.flag_rst);
}

static void TestTooShort(void) {
    uint8_t buf[19] = {0};
    tcp_header_t h;
    CHECK_EQ_INT(tcp_parse(buf, sizeof buf, &h), -1);
}

int main(void) {
    RUN(TestPureSyn);
    RUN(TestSynAck);
    RUN(TestXmasScan);
    RUN(TestTooShort);
    return TEST_MAIN_RESULT();
}
