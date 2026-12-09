#include "dup_ip.h"
#include "../common/test.h"

static const uint8_t host_ip[4] = {10, 0, 0, 5};
static const uint8_t mac_a[6] = {0x00, 0x11, 0x22, 0x33, 0x44, 0x55};
static const uint8_t mac_b[6] = {0xde, 0xad, 0xbe, 0xef, 0x00, 0x02};

/* Красный тест: один IPv4 объявлен с двумя MAC за окно — тревога на втором
 * объявлении. Падает через TODO() в dup_ip_observe. */
static void TestTwoMacsForOneIpWithinWindowAlarm(void) {
    dup_ip_detector_t d;
    dup_ip_init(&d);
    CHECK_EQ_INT(dup_ip_observe(&d, host_ip, mac_a, 100, 60), 0);
    CHECK_EQ_INT(dup_ip_observe(&d, host_ip, mac_b, 110, 60), 1);
}

int main(void) {
    RUN(TestTwoMacsForOneIpWithinWindowAlarm);
    return TEST_MAIN_RESULT();
}
