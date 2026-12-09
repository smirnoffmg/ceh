#include "wifi_scan.h"
#include "../common/test.h"

/* Эталон: beacon с SSID "TestNet", DS Parameter Set = 6, собран независимым
 * скриптом по 802.11 (24 байта MAC-заголовка, тело: 8+2+2, затем IE). */
static const uint8_t beacon_named[52] = {
    0x80, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x11, 0x22, 0x33, 0x44, 0x55,
    0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x00, 0x00, 0xEF, 0xCD, 0xAB, 0x89, 0x67, 0x45, 0x23, 0x01,
    0x64, 0x00, 0x11, 0x00, 0x00, 0x07, 0x54, 0x65, 0x73, 0x74, 0x4E, 0x65, 0x74, 0x01, 0x02, 0x82,
    0x84, 0x03, 0x01, 0x06,
};

/* Заглушка красного теста: остальные случаи плана из README пишутся по одному
 * перед реализацией. Сейчас тест падает через TODO() в wifi_beacon_parse. */
static void TestBeaconParsesSsidAndChannel(void) {
    wifi_beacon_t b;
    CHECK_EQ_INT(wifi_beacon_parse(beacon_named, sizeof beacon_named, &b), 0);
    CHECK_EQ_INT(b.ssid_len, 7);
    CHECK(memcmp(b.ssid, "TestNet", 7) == 0);
    CHECK_EQ_INT(b.channel, 6);
}

int main(void) {
    RUN(TestBeaconParsesSsidAndChannel);
    return TEST_MAIN_RESULT();
}
