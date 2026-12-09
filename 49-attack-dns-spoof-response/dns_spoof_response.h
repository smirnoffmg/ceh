#ifndef DNS_SPOOF_RESPONSE_H
#define DNS_SPOOF_RESPONSE_H

#include <stdint.h>
#include <stddef.h>

/* Собирает ответ с одной A-записью на запрос query (ровно один вопрос, QTYPE A,
 * QCLASS IN). ID и секция вопроса копируются из запроса. Возвращает длину ответа
 * или -1, если запрос некорректен, не A/IN, или cap мал. */
int dns_spoof_build_a_response(const uint8_t *query, size_t query_len,
                               const uint8_t addr[4], uint32_t ttl,
                               uint8_t *out, size_t cap);

#endif
