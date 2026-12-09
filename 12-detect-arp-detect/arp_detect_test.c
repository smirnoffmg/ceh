#include "arp_detect.h"
#include "../common/test.h"

static const uint8_t ip_a[4] = {10, 0, 0, 1};
static const uint8_t ip_b[4] = {10, 0, 0, 2};
static const uint8_t mac_1[6] = {0x00, 0x11, 0x22, 0x33, 0x44, 0x55};
static const uint8_t mac_2[6] = {0xde, 0xad, 0xbe, 0xef, 0x00, 0x01};

static void TestSameBindingTwiceNoAlarm(void) {
    arp_detector_t d;
    arp_detector_init(&d);
    CHECK_EQ_INT(arp_detector_observe(&d, ip_a, mac_1, 100, 60), 0);
    CHECK_EQ_INT(arp_detector_observe(&d, ip_a, mac_1, 110, 60), 0);
}

static void TestDifferentMacWithinWindowAlarms(void) {
    arp_detector_t d;
    arp_detector_init(&d);
    CHECK_EQ_INT(arp_detector_observe(&d, ip_a, mac_1, 100, 60), 0);
    CHECK_EQ_INT(arp_detector_observe(&d, ip_a, mac_2, 130, 60), 1);
}

static void TestDifferentMacAfterWindowNoAlarm(void) {
    arp_detector_t d;
    arp_detector_init(&d);
    CHECK_EQ_INT(arp_detector_observe(&d, ip_a, mac_1, 100, 60), 0);
    /* 61 секунда спустя — уже за окном в 60 секунд */
    CHECK_EQ_INT(arp_detector_observe(&d, ip_a, mac_2, 161, 60), 0);
}

static void TestExactlyAtWindowBoundaryAlarms(void) {
    arp_detector_t d;
    arp_detector_init(&d);
    CHECK_EQ_INT(arp_detector_observe(&d, ip_a, mac_1, 100, 60), 0);
    /* ровно на границе окна (now - window_sec == last_seen) — ещё тревога */
    CHECK_EQ_INT(arp_detector_observe(&d, ip_a, mac_2, 160, 60), 1);
}

static void TestDifferentIpsIndependent(void) {
    arp_detector_t d;
    arp_detector_init(&d);
    CHECK_EQ_INT(arp_detector_observe(&d, ip_a, mac_1, 100, 60), 0);
    CHECK_EQ_INT(arp_detector_observe(&d, ip_b, mac_2, 105, 60), 0);
}

static void TestAfterAlarmUpdatesBinding(void) {
    arp_detector_t d;
    arp_detector_init(&d);
    arp_detector_observe(&d, ip_a, mac_1, 100, 60);
    CHECK_EQ_INT(arp_detector_observe(&d, ip_a, mac_2, 110, 60), 1);
    /* теперь текущая привязка — mac_2; повтор mac_2 не тревога */
    CHECK_EQ_INT(arp_detector_observe(&d, ip_a, mac_2, 115, 60), 0);
}

int main(void) {
    RUN(TestSameBindingTwiceNoAlarm);
    RUN(TestDifferentMacWithinWindowAlarms);
    RUN(TestDifferentMacAfterWindowNoAlarm);
    RUN(TestExactlyAtWindowBoundaryAlarms);
    RUN(TestDifferentIpsIndependent);
    RUN(TestAfterAlarmUpdatesBinding);
    return TEST_MAIN_RESULT();
}
