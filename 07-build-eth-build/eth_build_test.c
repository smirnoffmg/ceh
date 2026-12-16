#include "eth_build.h"
#include "../common/test.h"

static void TestWrapsPayload(void) {
    uint8_t dst[6] = {0xff, 0xff, 0xff, 0xff, 0xff, 0xff};
    uint8_t src[6] = {0xde, 0xad, 0xbe, 0xef, 0x00, 0x01};
    uint8_t payload[4] = {0x01, 0x02, 0x03, 0x04};

    uint8_t out[14 + 4];
    int n = eth_build_frame(out, sizeof out, dst, src, 0x0806, payload, sizeof payload);

    CHECK_EQ_INT(n, 14 + 4);
    CHECK_EQ_MEM(out, dst, 6);
    CHECK_EQ_MEM(out + 6, src, 6);
    CHECK_EQ_INT(out[12], 0x08);
    CHECK_EQ_INT(out[13], 0x06);
    CHECK_EQ_MEM(out + 14, payload, 4);
}

static void TestBufferTooSmallWritesNothing(void) {
    uint8_t dst[6] = {0}, src[6] = {0};
    uint8_t payload[4] = {1, 2, 3, 4};
    uint8_t out[17]; /* на 1 байт меньше необходимого (14+4=18) */
    memset(out, 0xaa, sizeof out);

    int n = eth_build_frame(out, sizeof out, dst, src, 0x0800, payload, sizeof payload);
    CHECK_EQ_INT(n, -1);

    uint8_t untouched[17];
    memset(untouched, 0xaa, sizeof untouched);
    CHECK_EQ_MEM(out, untouched, sizeof out);
}

static void TestCompositionWithArpShapedPayload(void) {
    /* Байты совпадают с тем, что собрала бы arp_build_reply из задачи 06
     * для той же пары адресов (см. 06-build-arp-build/arp_build_test.c,
     * TestMatchesReferenceBytes) — здесь не связываемся с тем модулем
     * напрямую, а проверяем результат как эталонный литерал. */
    uint8_t arp_reply[28] = {
        0x00, 0x01, 0x08, 0x00, 0x06, 0x04, 0x00, 0x02,
        0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff,
        10, 0, 0, 1,
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55,
        10, 0, 0, 20
    };
    uint8_t dst[6] = {0x00, 0x11, 0x22, 0x33, 0x44, 0x55};
    uint8_t src[6] = {0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff};

    uint8_t out[14 + 28];
    int n = eth_build_frame(out, sizeof out, dst, src, 0x0806, arp_reply, sizeof arp_reply);

    CHECK_EQ_INT(n, 14 + 28);
    CHECK_EQ_MEM(out + 14, arp_reply, 28);
}

static void TestEmptyPayloadIsHeaderOnly(void) {
    uint8_t dst[6] = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06};
    uint8_t src[6] = {0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f};
    uint8_t none[1] = {0};
    uint8_t out[ETH_HEADER_LEN];

    int n = eth_build_frame(out, sizeof out, dst, src, 0x0800, none, 0);

    CHECK_EQ_INT(n, ETH_HEADER_LEN);
    CHECK_EQ_MEM(out, dst, 6);
    CHECK_EQ_MEM(out + 6, src, 6);
    CHECK_EQ_INT(out[12], 0x08);
    CHECK_EQ_INT(out[13], 0x00);
}

static void TestHeaderOnlyBufferOneShortWritesNothing(void) {
    uint8_t dst[6] = {0}, src[6] = {0};
    uint8_t none[1] = {0};
    uint8_t out[ETH_HEADER_LEN - 1];
    memset(out, 0xaa, sizeof out);

    int n = eth_build_frame(out, sizeof out, dst, src, 0x0800, none, 0);
    CHECK_EQ_INT(n, -1);

    uint8_t untouched[ETH_HEADER_LEN - 1];
    memset(untouched, 0xaa, sizeof untouched);
    CHECK_EQ_MEM(out, untouched, sizeof out);
}

int main(void) {
    RUN(TestWrapsPayload);
    RUN(TestBufferTooSmallWritesNothing);
    RUN(TestCompositionWithArpShapedPayload);
    RUN(TestEmptyPayloadIsHeaderOnly);
    RUN(TestHeaderOnlyBufferOneShortWritesNothing);
    return TEST_MAIN_RESULT();
}
