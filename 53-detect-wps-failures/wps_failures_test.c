#include "wps_failures.h"
#include "../common/test.h"

static const uint8_t kEnrollee[6] = {0x00, 0x02, 0x6f, 0x20, 0xb5, 0x84};

static void TestAlarmsAtThresholdWithinWindowAndResetsAfterIt(void) {
    wps_fail_detector_t d;
    wps_fail_detector_init(&d);

    CHECK_EQ_INT(wps_fail_observe_nack(&d, kEnrollee, 100, 60, 3), 0);
    CHECK_EQ_INT(wps_fail_observe_nack(&d, kEnrollee, 110, 60, 3), 0);
    CHECK_EQ_INT(wps_fail_observe_nack(&d, kEnrollee, 120, 60, 3), 1);

    /* окно (60 с от window_start=100) истекло: старые NACK не копятся */
    CHECK_EQ_INT(wps_fail_observe_nack(&d, kEnrollee, 200, 60, 3), 0);
}

int main(void) {
    RUN(TestAlarmsAtThresholdWithinWindowAndResetsAfterIt);
    return TEST_MAIN_RESULT();
}
