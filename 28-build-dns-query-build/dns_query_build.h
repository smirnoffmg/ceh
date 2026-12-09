#ifndef DNS_QUERY_BUILD_H
#define DNS_QUERY_BUILD_H

#include <stdint.h>
#include <stddef.h>

/* Пишет DNS-запрос типа A класса IN с RD=1 и одним вопросом в out.
 * name — доменное имя без точки в конце. Возвращает длину сообщения или -1, если
 * имя некорректно (пустая метка, метка длиннее 63 байт, имя длиннее 255 байт в
 * wire-формате) или out_cap меньше результата. */
int dns_build_query_a(uint8_t *out, size_t out_cap,
                      uint16_t ident, const char *name);

#endif
