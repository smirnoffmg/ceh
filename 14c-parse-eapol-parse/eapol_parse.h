#ifndef EAPOL_PARSE_H
#define EAPOL_PARSE_H

#include <stdint.h>
#include <stddef.h>

#define EAPOL_TYPE_KEY 3
#define EAPOL_DESC_WPA2 2
#define EAPOL_KEY_MIN_LEN 99

typedef struct {
    uint8_t  version;
    uint8_t  type;
    uint16_t length;
    uint8_t  descriptor_type;
    uint16_t key_info;
    uint16_t key_length;
    uint64_t replay_counter;
    uint8_t  nonce[32];
    uint8_t  mic[16];
    uint16_t key_data_length;
} eapol_key_t;

int eapol_parse_key(const uint8_t *buf, size_t len, eapol_key_t *out);

#endif
