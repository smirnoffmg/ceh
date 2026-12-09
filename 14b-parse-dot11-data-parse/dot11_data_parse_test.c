#include "dot11_data_parse.h"
#include "../common/test.h"

/* Заглушка красного теста: настоящие случаи пишутся первым шагом задачи,
 * до реализации. Сейчас тест падает через TODO() в dot11_parse_data. */
static void TestMinimalDataFrame(void) {
    uint8_t buf[24] = {0};
    buf[0] = 0x08; /* type=data, subtype=0 */
    dot11_data_header_t h;
    CHECK_EQ_INT(dot11_parse_data(buf, sizeof buf, &h), 24);
}

int main(void) {
    RUN(TestMinimalDataFrame);
    return TEST_MAIN_RESULT();
}
