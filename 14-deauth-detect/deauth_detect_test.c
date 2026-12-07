#include "deauth_detect.h"
#include "../common/test.h"

/* Кадр деаутентификации: Frame Control(2) Duration(2) Addr1(6) Addr2(6)
 * Addr3(6) SeqCtrl(2) ReasonCode(2) = 26 байт. Байт 0 Frame Control:
 * version=00, type=00 (management), subtype=1100 (deauth) -> 0xC0
 * (побитовая раскладка не процитирована из корпуса дословно для этой
 * задачи — см. README, сверить на реальном захвате перед боевым
 * использованием). Reason code 7 ("Class 3 frame received from a
 * nonassociated station") — little-endian в теле кадра. */
static void build_deauth(uint8_t buf[26], const uint8_t ap_mac[6],
                          const uint8_t victim_mac[6], uint16_t reason) {
    buf[0] = 0xC0;
    buf[1] = 0x00;
    buf[2] = 0x00; buf[3] = 0x00; /* duration */
    memcpy(buf + 4, victim_mac, 6);  /* addr1: receiver */
    memcpy(buf + 10, ap_mac, 6);     /* addr2: transmitter */
    memcpy(buf + 16, ap_mac, 6);     /* addr3: BSSID */
    buf[22] = 0x00; buf[23] = 0x00;  /* sequence control */
    buf[24] = reason & 0xff;         /* reason code, little-endian */
    buf[25] = (reason >> 8) & 0xff;
}

static const uint8_t kApMac[6] = {0x00, 0x02, 0x6f, 0x20, 0xb5, 0x84};
static const uint8_t kVictimMac[6] = {0xaa, 0xbb, 0xcc, 0x11, 0x22, 0x33};

static void TestParsesDeauthFrame(void) {
    uint8_t buf[26];
    build_deauth(buf, kApMac, kVictimMac, 7);

    dot11_mgmt_header_t h;
    CHECK_EQ_INT(dot11_parse_mgmt(buf, sizeof buf, &h), 0);
    CHECK_EQ_INT(h.type, 0);
    CHECK_EQ_INT(h.subtype, DOT11_SUBTYPE_DEAUTH);
    CHECK_EQ_MEM(h.addr2, kApMac, 6);
    CHECK_EQ_MEM(h.addr3, kApMac, 6);
    CHECK_EQ_MEM(h.addr1, kVictimMac, 6);
    CHECK_EQ_INT(h.reason_code, 7);
}

static void TestTooShortForMacHeader(void) {
    uint8_t buf[23] = {0};
    dot11_mgmt_header_t h;
    CHECK_EQ_INT(dot11_parse_mgmt(buf, sizeof buf, &h), -1);
}

static void TestTooShortForReasonCode(void) {
    /* 24-байтный MAC-заголовок есть целиком, а 2 байта reason code — нет
     * (buf длиной 25, не 26): для deauth-кадра этого недостаточно. */
    uint8_t full[26];
    build_deauth(full, kApMac, kVictimMac, 7);

    dot11_mgmt_header_t h;
    CHECK_EQ_INT(dot11_parse_mgmt(full, 25, &h), -1);
}

static void TestDetectorThresholdAndWindow(void) {
    deauth_detector_t d;
    deauth_detector_init(&d);

    int alarmed = 0;
    for (int i = 0; i < 10; i++) {
        alarmed = deauth_detector_observe(&d, kApMac, 100 + i, 60, 5);
        if (alarmed) break;
    }
    CHECK(alarmed); /* сработало до 10-го кадра, порог был 5 */

    /* Разные BSSID не смешиваются */
    uint8_t other_ap[6] = {0x00, 0x02, 0x6f, 0x20, 0xb5, 0x85};
    CHECK_EQ_INT(deauth_detector_observe(&d, other_ap, 101, 60, 5), 0);
}

static void TestLegitimateTimeoutDeauthLooksTheSameFromCountAlone(void) {
    /* Ложное срабатывание, зафиксированное явно (см. README): точка
     * доступа сама шлёт законный deauth при тайм-ауте неактивности
     * клиента. Пять последовательных обычных отключений по тайм-ауту (не
     * атака) неотличимы от пяти кадров атаки по одному только счётчику —
     * детектор поднимет тревогу в обоих случаях, это не баг, это предел
     * метода без дополнительного контекста. */
    deauth_detector_t d;
    deauth_detector_init(&d);
    int alarmed = 0;
    for (int i = 0; i < 5; i++) {
        alarmed = deauth_detector_observe(&d, kApMac, 100 + i * 10, 60, 5);
    }
    CHECK(alarmed);
}

int main(void) {
    RUN(TestParsesDeauthFrame);
    RUN(TestTooShortForMacHeader);
    RUN(TestTooShortForReasonCode);
    RUN(TestDetectorThresholdAndWindow);
    RUN(TestLegitimateTimeoutDeauthLooksTheSameFromCountAlone);
    return TEST_MAIN_RESULT();
}
