#include "dns_parse.h"
#include "../common/test.h"

static void TestQueryWwwExampleCom(void) {
    const uint8_t buf[] = {
        0x12, 0x34, 0x01, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x03, 0x77, 0x77, 0x77,
        0x07, 0x65, 0x78, 0x61, 0x6d, 0x70, 0x6c, 0x65,
        0x03, 0x63, 0x6f, 0x6d,
        0x00,
        0x00, 0x01, 0x00, 0x01
    };
    dns_message_t m;
    CHECK_EQ_INT(dns_parse(buf, sizeof buf, &m), 0);
    CHECK_EQ_INT(m.header.id, 0x1234);
    CHECK_EQ_INT(m.header.flags, 0x0100);
    CHECK_EQ_INT(m.header.qdcount, 1);
    CHECK(strcmp(m.question.qname, "www.example.com") == 0);
    CHECK_EQ_INT(m.question.qtype, 1);
    CHECK_EQ_INT(m.question.qclass, 1);
}

int main(void) {
    RUN(TestQueryWwwExampleCom);
    return TEST_MAIN_RESULT();
}
