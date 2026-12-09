#include "dns_query_build.h"
#include "../common/test.h"

/* Эталон посчитан независимым скриптом на Python (RFC 1035 §4.1), не вручную.
 * Заголовок: ID 0xabcd, флаги 0x0100 (RD=1), QDCOUNT=1; вопрос: метки 7 "example",
 * 3 "com", корневая метка 0; QTYPE=1 (A), QCLASS=1 (IN). */
static const uint8_t kWant[29] = {
    0xab, 0xcd, 0x01, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x07, 0x65, 0x78, 0x61, 0x6d, 0x70, 0x6c, 0x65,
    0x03, 0x63, 0x6f, 0x6d,
    0x00,
    0x00, 0x01, 0x00, 0x01
};

static void TestQueryAExampleCom(void) {
    uint8_t buf[64];
    CHECK_EQ_INT(dns_build_query_a(buf, sizeof buf, 0xabcd, "example.com"),
                 sizeof kWant);
    CHECK_EQ_MEM(buf, kWant, sizeof kWant);
    CHECK_EQ_INT(dns_build_query_a(buf, 10, 0xabcd, "example.com"), -1);
}

int main(void) {
    RUN(TestQueryAExampleCom);
    return TEST_MAIN_RESULT();
}
