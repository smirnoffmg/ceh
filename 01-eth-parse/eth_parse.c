#include "eth_parse.h"
#include <string.h>

int eth_parse(const uint8_t *buf, size_t len, eth_header_t *out) {
  if (len < ETH_HEADER_LEN) {
    return -1;
  }

  memcpy(out->dst_mac, buf, 6);
  memcpy(out->src_mac, buf + 6, 6);

  out->ethertype = (uint16_t)((buf[12] << 8) | buf[13]);

  return 0;
}
