#include "syn_scan.h"
#include "../common/test.h"

static const uint8_t scanner_ip[4] = {203, 0, 113, 50};

/* Красный тест: 10 SYN-only на разные порты за окно, порог 10 портов.
 * Падает через TODO() в syn_scan_observe. */
static void TestSynOnlyManyPortsAlarms(void) {
    syn_scan_detector_t d;
    syn_scan_init(&d);
    int alarmed = 0;
    for (uint16_t port = 20; port < 30; port++) {
        alarmed = syn_scan_observe(&d, scanner_ip, port, TCP_FLAG_SYN, 100, 60, 10);
    }
    CHECK_EQ_INT(alarmed, 1);
}

int main(void) {
    RUN(TestSynOnlyManyPortsAlarms);
    return TEST_MAIN_RESULT();
}
