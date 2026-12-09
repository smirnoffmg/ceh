#include "passive_inventory.h"
#include "../common/test.h"

/* Заглушка красного теста: остальные шаги плана из README пишутся по одному
 * перед реализацией. Сейчас тест падает через TODO() в inventory_init. */
static void TestObserveArpCreatesRow(void) {
    inventory_t inv;
    const uint8_t ip[4] = {10, 0, 0, 5};
    const uint8_t mac[6] = {0x00, 0x11, 0x22, 0x33, 0x44, 0x55};
    inventory_init(&inv);
    CHECK_EQ_INT(inventory_observe_arp(&inv, ip, mac), 0);
    CHECK_EQ_INT(inv.count, 1);
    CHECK_EQ_INT(inv.rows[0].has_ip, 1);
    CHECK_EQ_MEM(inv.rows[0].mac, mac, 6);
}

int main(void) {
    RUN(TestObserveArpCreatesRow);
    return TEST_MAIN_RESULT();
}
