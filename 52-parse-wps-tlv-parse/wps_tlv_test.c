#include "wps_tlv.h"
#include "../common/test.h"

/* Эталон получен скриптом /tmp/wps_ref.py, а не из реализации: Version
 * (0x104A, length 1), Message Type (0x1022, length 1), Configuration Error
 * (0x1009, length 2). Длины и типы — big-endian. */
static const uint8_t kMessage[16] = {
    0x10, 0x4a, 0x00, 0x01, 0x10,
    0x10, 0x22, 0x00, 0x01, 0x0e,
    0x10, 0x09, 0x00, 0x02, 0x00, 0x00,
};

static void TestParsesAttributeAtOffsetAndRejectsTruncation(void) {
    wps_tlv_t t;

    CHECK_EQ_INT(wps_tlv_parse_at(kMessage, sizeof kMessage, 0, &t), 0);
    CHECK_EQ_INT(t.type, 0x104a);
    CHECK_EQ_INT(t.length, 1);
    CHECK_EQ_INT(t.value_offset, 4);

    CHECK_EQ_INT(wps_tlv_parse_at(kMessage, sizeof kMessage, 5, &t), 0);
    CHECK_EQ_INT(t.type, 0x1022);
    CHECK_EQ_INT(t.length, 1);
    CHECK_EQ_INT(t.value_offset, 9);

    /* заголовок обрезан: 3 байта вместо 4 */
    CHECK_EQ_INT(wps_tlv_parse_at(kMessage, 3, 0, &t), -1);
    /* заголовок цел, а length=1 — значения в буфере нет */
    CHECK_EQ_INT(wps_tlv_parse_at(kMessage, 4, 0, &t), -1);
}

int main(void) {
    RUN(TestParsesAttributeAtOffsetAndRejectsTruncation);
    return TEST_MAIN_RESULT();
}
