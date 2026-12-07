#include "port_classify.h"
#include "../common/test.h"

static void TestNoReplyIsFiltered(void) {
    CHECK_EQ_INT(classify_port(0, 0, 0), PORT_FILTERED);
}

static void TestRstIsClosed(void) {
    CHECK_EQ_INT(classify_port(1, 0, 1), PORT_CLOSED);
}

static void TestSynAckIsOpen(void) {
    CHECK_EQ_INT(classify_port(1, 1, 0), PORT_OPEN);
}

static void TestUnexpectedReplyIsFiltered(void) {
    /* got_reply=1, но ни SYN/ACK, ни RST не взведены — решение этой
     * задачи: трактовать как PORT_FILTERED (что-то ответило, но не то,
     * что ожидал SYN-скан), а не как неопределённое поведение. */
    CHECK_EQ_INT(classify_port(1, 0, 0), PORT_FILTERED);
}

int main(void) {
    RUN(TestNoReplyIsFiltered);
    RUN(TestRstIsClosed);
    RUN(TestSynAckIsOpen);
    RUN(TestUnexpectedReplyIsFiltered);
    return TEST_MAIN_RESULT();
}
