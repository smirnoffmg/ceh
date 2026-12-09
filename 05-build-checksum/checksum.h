#ifndef CEH_CHECKSUM_H
#define CEH_CHECKSUM_H

#include <stdint.h>
#include <stddef.h>

/* RFC 1071: сумма 16-битных слов с переносом через старший бит,
 * результат инвертирован. Нечётный последний байт дополняется нулём. */
uint16_t checksum16(const uint8_t *buf, size_t len);

#endif
