#include <string.h>
#include "http_request_line.h"
#include "../common/test.h"

static void TestRequestLineAndHost(void) {
    const char *raw = "GET /index.html HTTP/1.1\r\nHost: example.com\r\n\r\n";
    http_request_t r;
    CHECK_EQ_INT(http_parse_request((const uint8_t *)raw, strlen(raw), &r), HTTP_OK);
    CHECK(strcmp(r.method, "GET") == 0);
    CHECK(strcmp(r.target, "/index.html") == 0);
    CHECK(strcmp(r.version, "HTTP/1.1") == 0);
    CHECK_EQ_INT(r.has_host, 1);
    CHECK(strcmp(r.host, "example.com") == 0);
}

int main(void) {
    RUN(TestRequestLineAndHost);
    return TEST_MAIN_RESULT();
}
