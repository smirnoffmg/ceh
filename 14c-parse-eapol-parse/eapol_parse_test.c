#include "eapol_parse.h"
#include "../common/test.h"

/* Заглушка красного теста: настоящие случаи пишутся первым шагом задачи,
 * до реализации. Сейчас тест падает через TODO() в eapol_parse_key. */
static void TestShortBufferRejected(void) {
    uint8_t buf[EAPOL_KEY_MIN_LEN - 1] = {0};
    eapol_key_t k;
    CHECK_EQ_INT(eapol_parse_key(buf, sizeof buf, &k), -1);
}

int main(void) {
    RUN(TestShortBufferRejected);
    return TEST_MAIN_RESULT();
}
