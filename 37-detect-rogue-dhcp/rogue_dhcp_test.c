#include "rogue_dhcp.h"
#include "../common/test.h"

static const uint8_t legit_server[4] = {192, 168, 1, 1};
static const uint8_t rogue_server[4] = {192, 168, 1, 66};

/* Красный тест: два разных server identifier в OFFER за окно — тревога на
 * втором. Падает через TODO() в rogue_dhcp_observe_offer. */
static void TestTwoServersInWindowAlarm(void) {
    rogue_dhcp_detector_t d;
    rogue_dhcp_init(&d);
    CHECK_EQ_INT(rogue_dhcp_observe_offer(&d, legit_server, 100, 60), 0);
    CHECK_EQ_INT(rogue_dhcp_observe_offer(&d, rogue_server, 105, 60), 1);
}

int main(void) {
    RUN(TestTwoServersInWindowAlarm);
    return TEST_MAIN_RESULT();
}
