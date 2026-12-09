#include "port_scanner.h"
#include "../common/test.h"

/* Заглушка красного теста: остальные шаги плана из README пишутся по одному
 * перед реализацией. Сейчас тест падает через TODO() в ports_parse. */
static void TestParsesPortList(void) {
    uint16_t ports[64];
    CHECK_EQ_INT(ports_parse("22,80,1000-1024", ports, 64), 27);
    CHECK_EQ_INT(ports[0], 22);
    CHECK_EQ_INT(ports[1], 80);
    CHECK_EQ_INT(ports[2], 1000);
}

int main(void) {
    RUN(TestParsesPortList);
    return TEST_MAIN_RESULT();
}
