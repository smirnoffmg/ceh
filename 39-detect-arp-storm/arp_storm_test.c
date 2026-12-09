#include "arp_storm.h"
#include "../common/test.h"

/* Красный тест: три ARP-кадра от разных источников за окно, порог 3 —
 * тревога на третьем. Падает через TODO() в arp_storm_observe. */
static void TestThreeFramesWithinWindowAlarm(void) {
    arp_storm_detector_t d;
    arp_storm_init(&d);
    CHECK_EQ_INT(arp_storm_observe(&d, 100, 10, 3), 0);
    CHECK_EQ_INT(arp_storm_observe(&d, 102, 10, 3), 0);
    CHECK_EQ_INT(arp_storm_observe(&d, 104, 10, 3), 1);
}

int main(void) {
    RUN(TestThreeFramesWithinWindowAlarm);
    return TEST_MAIN_RESULT();
}
