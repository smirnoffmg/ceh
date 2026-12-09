#ifndef TLS_SNI_PARSE_H
#define TLS_SNI_PARSE_H

#include <stdint.h>
#include <stddef.h>

#define TLS_SNI_MAX_HOSTNAME 255

typedef struct {
    uint8_t has_sni;
    char    hostname[TLS_SNI_MAX_HOSTNAME + 1];
} tls_sni_t;

int tls_sni_parse(const uint8_t *buf, size_t len, tls_sni_t *out);

#endif
