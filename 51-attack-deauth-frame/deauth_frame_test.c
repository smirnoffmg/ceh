#include "deauth_frame.h"
#include "../common/test.h"

/* Эталон: Frame Control 0xC0 0x00 (management, deauth), duration 0,
 * addr1 = жертва, addr2 = addr3 = BSSID точки доступа, sequence control 0,
 * reason 7 little-endian. Посчитан независимым скриптом (см. README). */
static const uint8_t kDeauth[DEAUTH_FRAME_LEN] = {
    0xc0, 0x00, 0x00, 0x00, 0xaa, 0xbb, 0xcc, 0x11, 0x22, 0x33, 0x00, 0x02,
    0x6f, 0x20, 0xb5, 0x84, 0x00, 0x02, 0x6f, 0x20, 0xb5, 0x84, 0x00, 0x00,
    0x07, 0x00,
};

static void TestBuildsSingleDeauthFrame(void) {
    const uint8_t ap[6] = {0x00, 0x02, 0x6f, 0x20, 0xb5, 0x84};
    const uint8_t victim[6] = {0xaa, 0xbb, 0xcc, 0x11, 0x22, 0x33};
    uint8_t out[DEAUTH_FRAME_LEN];

    CHECK_EQ_INT(deauth_frame_build(ap, victim, 7, out, sizeof out), DEAUTH_FRAME_LEN);
    CHECK_EQ_MEM(out, kDeauth, DEAUTH_FRAME_LEN);

    uint8_t small[DEAUTH_FRAME_LEN - 1];
    CHECK_EQ_INT(deauth_frame_build(ap, victim, 7, small, sizeof small), -1);
}

int main(void) {
    RUN(TestBuildsSingleDeauthFrame);
    return TEST_MAIN_RESULT();
}
