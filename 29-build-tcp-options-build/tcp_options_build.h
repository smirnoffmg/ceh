#ifndef TCP_OPTIONS_BUILD_H
#define TCP_OPTIONS_BUILD_H

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

#define TCP_OPTIONS_MAX_LEN 40

typedef struct {
    bool     has_mss;
    uint16_t mss;
    bool     has_sack_permitted;
    bool     has_timestamps;
    uint32_t tsval;
    uint32_t tsecr;
    bool     has_wscale;
    uint8_t  wscale;
} tcp_options_t;

/* Кодирует включённые опции в порядке MSS, SACK-Permitted, Timestamps, Window Scale
 * и дополняет нулями до кратности 4. Возвращает длину (кратна 4) или -1, если
 * результат больше TCP_OPTIONS_MAX_LEN или не помещается в out_cap. */
int tcp_options_encode(uint8_t *out, size_t out_cap, const tcp_options_t *opts);

/* Значение поля Data Offset (в 32-битных словах): 5 + options_len / 4.
 * Возвращает -1, если options_len не кратен 4 или больше TCP_OPTIONS_MAX_LEN. */
int tcp_data_offset(size_t options_len);

#endif
