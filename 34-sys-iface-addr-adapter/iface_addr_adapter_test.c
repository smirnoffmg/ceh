#include "iface_addr_adapter.h"
#include "../common/test.h"
#include <arpa/inet.h>
#include <netinet/in.h>
#include <string.h>
#include <sys/socket.h>

/* Подмена getifaddrs/freeifaddrs: список строится в памяти, release считает вызовы. */
static struct ifaddrs *g_list;
static int g_release_calls;

static int fake_enumerate(struct ifaddrs **ifap) {
    *ifap = g_list;
    return 0;
}

static void fake_release(struct ifaddrs *ifa) {
    (void)ifa;
    g_release_calls++;
}

static void TestFindsIPv4AfterSkippingOtherFamilies(void) {
    struct sockaddr_in v4 = {0};
    struct sockaddr_in6 v6 = {0};
    struct ifaddrs nodes[3];
    uint32_t got = 0;
    ifaddrs_api_t api = {fake_enumerate, fake_release};

    v4.sin_family = AF_INET;
    v4.sin_addr.s_addr = htonl(0xC0A80105u); /* 192.168.1.5 */
    v6.sin6_family = AF_INET6;

    memset(nodes, 0, sizeof nodes);
    nodes[0].ifa_name = "en0";
    nodes[0].ifa_addr = (struct sockaddr *)&v6;
    nodes[0].ifa_next = &nodes[1];
    nodes[1].ifa_name = "utun0";
    nodes[1].ifa_addr = NULL;
    nodes[1].ifa_next = &nodes[2];
    nodes[2].ifa_name = "en0";
    nodes[2].ifa_addr = (struct sockaddr *)&v4;
    g_list = nodes;
    g_release_calls = 0;

    CHECK_EQ_INT(iface_ipv4_lookup(&api, "en0", &got), 0);
    CHECK_EQ_INT(got, htonl(0xC0A80105u));
    CHECK_EQ_INT(g_release_calls, 1);
}

int main(void) {
    RUN(TestFindsIPv4AfterSkippingOtherFamilies);
    return TEST_MAIN_RESULT();
}
