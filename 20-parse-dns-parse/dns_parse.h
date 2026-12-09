#ifndef DNS_PARSE_H
#define DNS_PARSE_H

#include <stdint.h>
#include <stddef.h>

#define DNS_HEADER_LEN 12
#define DNS_MAX_NAME_WIRE 255

typedef struct {
    uint16_t id;
    uint16_t flags;
    uint16_t qdcount;
    uint16_t ancount;
    uint16_t nscount;
    uint16_t arcount;
} dns_header_t;

typedef struct {
    char     qname[256];
    uint16_t qtype;
    uint16_t qclass;
} dns_question_t;

typedef struct {
    dns_header_t   header;
    dns_question_t question;
} dns_message_t;

int dns_parse(const uint8_t *buf, size_t len, dns_message_t *out);

#endif
