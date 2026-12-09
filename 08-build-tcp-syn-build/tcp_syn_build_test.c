#include "tcp_syn_build.h"
#include "../common/test.h"

/* Контрольная сумма test-only, независимая от реализации в tcp_syn_build.c:
 * нужна, чтобы проверить свойство "сумма всего блока равна 0", а не просто
 * свериться с той же (возможно, ошибочной) реализацией. */
static uint16_t ref_checksum16(const uint8_t *buf, size_t len) {
    uint32_t sum = 0;
    size_t i = 0;
    for (; i + 1 < len; i += 2) {
        sum += ((uint32_t)buf[i] << 8) | buf[i + 1];
    }
    if (i < len) {
        sum += (uint32_t)buf[i] << 8;
    }
    while (sum >> 16) {
        sum = (sum & 0xffff) + (sum >> 16);
    }
    return (uint16_t)(~sum & 0xffff);
}

/* Эталонный пакет: src=10.0.0.20:54321 -> dst=10.0.0.1:80, seq=1000, SYN.
 * Байты и обе контрольные суммы пересчитаны независимым скриптом на
 * Python (RFC 1071 + псевдозаголовок Comer, разд. 13.9) — см. README. */
static const uint8_t kExpected[TCP_SYN_PACKET_LEN] = {
    0x45, 0x00, 0x00, 0x28, 0x00, 0x00, 0x40, 0x00, 0x40, 0x06, 0x26, 0xbc,
    0x0a, 0x00, 0x00, 0x14, 0x0a, 0x00, 0x00, 0x01,
    0xd4, 0x31, 0x00, 0x50, 0x00, 0x00, 0x03, 0xe8, 0x00, 0x00, 0x00, 0x00,
    0x50, 0x02, 0xff, 0xff, 0xc3, 0x64, 0x00, 0x00
};

static void TestMatchesReferenceBytes(void) {
    uint8_t src_ip[4] = {10, 0, 0, 20};
    uint8_t dst_ip[4] = {10, 0, 0, 1};
    uint8_t out[TCP_SYN_PACKET_LEN];

    CHECK_EQ_INT(tcp_build_syn(out, sizeof out, src_ip, dst_ip, 54321, 80, 1000), 0);
    CHECK_EQ_MEM(out, kExpected, TCP_SYN_PACKET_LEN);
}

static void TestIpChecksumIsSelfConsistent(void) {
    uint8_t src_ip[4] = {10, 0, 0, 20};
    uint8_t dst_ip[4] = {10, 0, 0, 1};
    uint8_t out[TCP_SYN_PACKET_LEN];
    tcp_build_syn(out, sizeof out, src_ip, dst_ip, 54321, 80, 1000);

    CHECK_EQ_INT(ref_checksum16(out, 20), 0);
}

static void TestTcpPseudoHeaderChecksumIsSelfConsistent(void) {
    uint8_t src_ip[4] = {10, 0, 0, 20};
    uint8_t dst_ip[4] = {10, 0, 0, 1};
    uint8_t out[TCP_SYN_PACKET_LEN];
    tcp_build_syn(out, sizeof out, src_ip, dst_ip, 54321, 80, 1000);

    uint8_t pseudo_plus_tcp[12 + 20];
    memcpy(pseudo_plus_tcp, src_ip, 4);
    memcpy(pseudo_plus_tcp + 4, dst_ip, 4);
    pseudo_plus_tcp[8] = 0;
    pseudo_plus_tcp[9] = 6;   /* protocol = TCP */
    pseudo_plus_tcp[10] = 0;
    pseudo_plus_tcp[11] = 20; /* TCP length */
    memcpy(pseudo_plus_tcp + 12, out + 20, 20);

    CHECK_EQ_INT(ref_checksum16(pseudo_plus_tcp, sizeof pseudo_plus_tcp), 0);
}

static void TestOnlySynFlagSet(void) {
    uint8_t src_ip[4] = {10, 0, 0, 20};
    uint8_t dst_ip[4] = {10, 0, 0, 1};
    uint8_t out[TCP_SYN_PACKET_LEN];
    tcp_build_syn(out, sizeof out, src_ip, dst_ip, 54321, 80, 1000);

    uint8_t flags = out[33]; /* байт 13 TCP-заголовка = байт 33 всего пакета */
    CHECK_EQ_INT(flags, 0x02);
}

static void TestBufferTooSmall(void) {
    uint8_t src_ip[4] = {10, 0, 0, 20};
    uint8_t dst_ip[4] = {10, 0, 0, 1};
    uint8_t out[TCP_SYN_PACKET_LEN - 1];
    CHECK_EQ_INT(tcp_build_syn(out, sizeof out, src_ip, dst_ip, 54321, 80, 1000), -1);
}

int main(void) {
    RUN(TestMatchesReferenceBytes);
    RUN(TestIpChecksumIsSelfConsistent);
    RUN(TestTcpPseudoHeaderChecksumIsSelfConsistent);
    RUN(TestOnlySynFlagSet);
    RUN(TestBufferTooSmall);
    return TEST_MAIN_RESULT();
}
