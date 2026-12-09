#include "radiotap_parse.h"
#include "../common/test.h"

/* Заглушка красного теста: настоящие случаи пишутся первым шагом задачи,
 * до реализации. Сейчас тест падает через TODO() в radiotap_parse. */
static void TestMinimalHeader(void) {
    const uint8_t buf[8] = {0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00};
    radiotap_header_t h;
    CHECK_EQ_INT(radiotap_parse(buf, sizeof buf, &h), 0);
    CHECK_EQ_INT(h.length, 8);
}

int main(void) {
    RUN(TestMinimalHeader);
    return TEST_MAIN_RESULT();
}
