#include "ipv4_parse.h"
#include "../common/test.h"

/* Корректный заголовок IPv4 без опций: ihl=5, ttl=64, proto=TCP,
 * src=10.0.0.20, dst=10.0.0.1, контрольная сумма пересчитана и верна
 * (проверено независимым скриптом на RFC 1071, см. README). */
static const uint8_t kValid[20] = {
    0x45, 0x00, 0x00, 0x28, 0x12, 0x34, 0x40, 0x00,
    0x40, 0x06, 0x14, 0x88, 0x0a, 0x00, 0x00, 0x14,
    0x0a, 0x00, 0x00, 0x01
};

static void TestParsesFields(void) {
    ipv4_header_t h;
    CHECK_EQ_INT(ipv4_parse(kValid, sizeof kValid, &h), 0);
    CHECK_EQ_INT(h.ihl, 5);
    CHECK_EQ_INT(h.protocol, IPV4_PROTO_TCP);
    CHECK_EQ_INT(h.ttl, 64);
    CHECK_EQ_INT(h.total_length, 40);
    uint8_t want_src[4] = {10, 0, 0, 20};
    uint8_t want_dst[4] = {10, 0, 0, 1};
    CHECK_EQ_MEM(h.src_ip, want_src, 4);
    CHECK_EQ_MEM(h.dst_ip, want_dst, 4);
}

static void TestTooShort(void) {
    uint8_t buf[19];
    memcpy(buf, kValid, sizeof buf);
    ipv4_header_t h;
    CHECK_EQ_INT(ipv4_parse(buf, sizeof buf, &h), -1);
}

static void TestChecksumValidOnGoodPacket(void) {
    CHECK(ipv4_checksum_valid(kValid, sizeof kValid));
}

static void TestChecksumInvalidOnCorruptedPacket(void) {
    uint8_t corrupt[20];
    memcpy(corrupt, kValid, sizeof corrupt);
    corrupt[15] ^= 0x01; /* один бит в dst_ip меняет сумму, поля всё ещё читаются */

    ipv4_header_t h;
    CHECK_EQ_INT(ipv4_parse(corrupt, sizeof corrupt, &h), 0); /* поля разбираются */
    CHECK(!ipv4_checksum_valid(corrupt, sizeof corrupt));     /* но сумма не сходится */
}

int main(void) {
    RUN(TestParsesFields);
    RUN(TestTooShort);
    RUN(TestChecksumValidOnGoodPacket);
    RUN(TestChecksumInvalidOnCorruptedPacket);
    return TEST_MAIN_RESULT();
}
