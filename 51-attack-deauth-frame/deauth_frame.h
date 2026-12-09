#ifndef DEAUTH_FRAME_H
#define DEAUTH_FRAME_H

#include <stdint.h>
#include <stddef.h>

#define DEAUTH_FRAME_LEN 26

/* Собирает один кадр деаутентификации (management, subtype 0x0C) от точки
 * доступа ap_bssid к клиенту victim с reason code. Возвращает DEAUTH_FRAME_LEN
 * или -1, если cap мал. */
int deauth_frame_build(const uint8_t ap_bssid[6], const uint8_t victim[6],
                       uint16_t reason, uint8_t *out, size_t cap);

#endif
