#include "icmp_flood.h"
#include "../common/test.h"

static const uint8_t flooder_ip[4] = {198, 51, 100, 9};

/* Красный тест: пять echo request от одного источника за окно, порог 5 —
 * тревога на пятом. Падает через TODO() в icmp_flood_observe. */
static void TestEchoRequestsOverThresholdAlarm(void) {
    icmp_flood_detector_t d;
    icmp_flood_init(&d);
    int alarmed = 0;
    for (int i = 0; i < 5; i++) {
        alarmed = icmp_flood_observe(&d, flooder_ip, ICMP_TYPE_ECHO_REQUEST, 100 + i, 60, 5);
    }
    CHECK_EQ_INT(alarmed, 1);
}

int main(void) {
    RUN(TestEchoRequestsOverThresholdAlarm);
    return TEST_MAIN_RESULT();
}
