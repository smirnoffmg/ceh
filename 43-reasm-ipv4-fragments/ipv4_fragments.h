#ifndef IPV4_FRAGMENTS_H
#define IPV4_FRAGMENTS_H

#include <stdint.h>
#include <stddef.h>

#define REASM_MAX_SLOTS     4
#define REASM_MAX_FRAGMENTS 16
#define REASM_MAX_PAYLOAD   65535
#define REASM_TIMEOUT_SEC   15

typedef struct {
    uint8_t  src[4];
    uint8_t  dst[4];
    uint16_t id;
    uint8_t  protocol;
} ipv4_frag_key_t;

typedef enum {
    REASM_INCOMPLETE = 0,
    REASM_COMPLETE,
    REASM_ERR_INVALID,
    REASM_ERR_LIMIT,
    REASM_ERR_NOSLOT,
} reasm_status_t;

typedef struct {
    ipv4_frag_key_t key;
    uint16_t        length;
    uint8_t         payload[REASM_MAX_PAYLOAD];
} reasm_datagram_t;

typedef struct {
    int             in_use;
    ipv4_frag_key_t key;
    uint32_t        first_seen;
    uint16_t        fragments;
    int             have_last;
    uint16_t        total;
    uint16_t        max_end;
    uint16_t        covered;
    uint8_t         buf[REASM_MAX_PAYLOAD];
    uint8_t         mask[(REASM_MAX_PAYLOAD + 7) / 8];
} reasm_slot_t;

typedef struct {
    reasm_slot_t slots[REASM_MAX_SLOTS];
} reasm_t;

void reasm_init(reasm_t *r);
void reasm_expire(reasm_t *r, uint32_t now);
reasm_status_t reasm_feed(reasm_t *r, const uint8_t *pkt, size_t len,
                          uint32_t now, reasm_datagram_t *out);

#endif
