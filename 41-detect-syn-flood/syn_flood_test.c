#include "syn_flood.h"
#include "../common/test.h"

static const uint8_t victim[4] = {192, 0, 2, 80};

/* Красный тест: три SYN на один dst с разных источников, порог 3 — тревога
 * на третьем. Падает через TODO() в syn_flood_observe_syn. */
static void TestHalfOpenTowardsOneTargetAlarm(void) {
    syn_flood_detector_t d;
    syn_flood_init(&d, 75, 3);
    uint8_t s1[4] = {203, 0, 113, 1};
    uint8_t s2[4] = {203, 0, 113, 2};
    uint8_t s3[4] = {203, 0, 113, 3};
    CHECK_EQ_INT(syn_flood_observe_syn(&d, s1, victim, 100), 0);
    CHECK_EQ_INT(syn_flood_observe_syn(&d, s2, victim, 101), 0);
    CHECK_EQ_INT(syn_flood_observe_syn(&d, s3, victim, 102), 1);
}

int main(void) {
    RUN(TestHalfOpenTowardsOneTargetAlarm);
    return TEST_MAIN_RESULT();
}
