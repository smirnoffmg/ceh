#include "dns_race.h"
#include "../common/test.h"

static const uint8_t real_addr[4] = {93, 184, 216, 34};
static const uint8_t forged_addr[4] = {198, 51, 100, 66};

/* Красный тест: два ответа с одним txid и именем, но разными адресами в
 * окне — тревога на втором. Падает через TODO() в dns_race_observe_response. */
static void TestSameTxidDifferentAddrAlarm(void) {
    dns_race_detector_t d;
    dns_race_init(&d);
    CHECK_EQ_INT(dns_race_observe_response(&d, 0x1a2b, "example.test", real_addr, 100, 5), 0);
    CHECK_EQ_INT(dns_race_observe_response(&d, 0x1a2b, "example.test", forged_addr, 101, 5), 1);
}

int main(void) {
    RUN(TestSameTxidDifferentAddrAlarm);
    return TEST_MAIN_RESULT();
}
