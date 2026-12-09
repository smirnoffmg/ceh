#include "ttl_anomaly.h"
#include "../common/test.h"

static const uint8_t host_ip[4] = {192, 0, 2, 20};

/* Красный тест: TTL 60 (оценка начального 64, 4 хопа), затем TTL 20
 * (оценка 32, 12 хопов) — разница 8 хопов при допуске 2, тревога.
 * Падает через TODO() в ttl_detector_observe. */
static void TestHopCountJumpAlarms(void) {
    ttl_detector_t d;
    ttl_detector_init(&d);
    CHECK_EQ_INT(ttl_detector_observe(&d, host_ip, 60, 100, 300, 2), 0);
    CHECK_EQ_INT(ttl_detector_observe(&d, host_ip, 20, 110, 300, 2), 1);
}

int main(void) {
    RUN(TestHopCountJumpAlarms);
    return TEST_MAIN_RESULT();
}
