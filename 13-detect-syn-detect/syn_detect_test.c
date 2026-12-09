#include "syn_detect.h"
#include "../common/test.h"

/* Контракт этой реализации (зафиксирован осознанно, см. README):
 * is_scanning(src, min_syn) == true, когда
 *   syn_count >= min_syn && completed_count * 10 < syn_count
 * т.е. меньше 10% SYN от источника довели до конца рукопожатие. */

static const uint8_t scanner_ip[4] = {203, 0, 113, 50};
static const uint8_t client_ip[4] = {198, 51, 100, 7};

static void TestScannerManySynNoCompletion(void) {
    syn_detector_t d;
    syn_detector_init(&d);
    for (int i = 0; i < 20; i++) {
        syn_detector_observe_syn(&d, scanner_ip, 100 + i, 60);
    }
    CHECK_EQ_INT(syn_detector_is_scanning(&d, scanner_ip, 10), 1);
}

static void TestOrdinaryClientAllCompleted(void) {
    syn_detector_t d;
    syn_detector_init(&d);
    for (int i = 0; i < 20; i++) {
        syn_detector_observe_syn(&d, client_ip, 100 + i, 60);
        syn_detector_observe_completed(&d, client_ip, 100 + i, 60);
    }
    CHECK_EQ_INT(syn_detector_is_scanning(&d, client_ip, 10), 0);
}

static void TestUnseenSourceIsNotScanning(void) {
    syn_detector_t d;
    syn_detector_init(&d);
    uint8_t unseen[4] = {1, 2, 3, 4};
    CHECK_EQ_INT(syn_detector_is_scanning(&d, unseen, 1), 0);
}

static void TestBelowThresholdSynCountIsNotScanning(void) {
    syn_detector_t d;
    syn_detector_init(&d);
    for (int i = 0; i < 5; i++) {
        syn_detector_observe_syn(&d, scanner_ip, 100 + i, 60);
    }
    /* 5 SYN без завершения — ниже min_syn=10, ещё рано бить тревогу */
    CHECK_EQ_INT(syn_detector_is_scanning(&d, scanner_ip, 10), 0);
}

static void TestBurstWithPartialCompletionNotFlagged(void) {
    /* Ложное срабатывание, которое нужно не поймать: нагрузочный клиент
     * открыл 20 соединений разом, 5 из них уже успели завершиться к
     * моменту проверки (остальные 15 — ещё в процессе, не обязательно
     * сканирование). При доле завершённых 25% (выше порога 10%) детектор
     * не должен поднимать тревогу. */
    syn_detector_t d;
    syn_detector_init(&d);
    for (int i = 0; i < 20; i++) {
        syn_detector_observe_syn(&d, client_ip, 100, 60);
    }
    for (int i = 0; i < 5; i++) {
        syn_detector_observe_completed(&d, client_ip, 100, 60);
    }
    CHECK_EQ_INT(syn_detector_is_scanning(&d, client_ip, 10), 0);
}

static void TestWindowResetsOldActivity(void) {
    syn_detector_t d;
    syn_detector_init(&d);
    for (int i = 0; i < 20; i++) {
        syn_detector_observe_syn(&d, scanner_ip, 100 + i, 60);
    }
    CHECK_EQ_INT(syn_detector_is_scanning(&d, scanner_ip, 10), 1);

    /* далеко за пределами окна — старая активность не должна сохраняться */
    syn_detector_observe_syn(&d, scanner_ip, 1000, 60);
    CHECK_EQ_INT(syn_detector_is_scanning(&d, scanner_ip, 10), 0);
}

int main(void) {
    RUN(TestScannerManySynNoCompletion);
    RUN(TestOrdinaryClientAllCompleted);
    RUN(TestUnseenSourceIsNotScanning);
    RUN(TestBelowThresholdSynCountIsNotScanning);
    RUN(TestBurstWithPartialCompletionNotFlagged);
    RUN(TestWindowResetsOldActivity);
    return TEST_MAIN_RESULT();
}
