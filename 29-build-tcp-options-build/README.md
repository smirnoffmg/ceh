# Задача 29. Кодирование TCP-опций

Опции TCP, которые стек ставит в SYN: MSS, SACK-Permitted, Timestamps, Window Scale. От них зависит, как удалённая сторона будет вести соединение. Задача — собрать байты опций с паддингом до 4 байт и выставить Data Offset, который зависит от их длины.

```c
int tcp_options_encode(uint8_t *out, size_t out_cap, const tcp_options_t *opts);
int tcp_data_offset(size_t options_len);
```

## Раскладка

Источники:
- RFC 793 «Transmission Control Protocol», <https://www.rfc-editor.org/rfc/rfc793>: раздел «Options» (End of Option List, kind 0; No-Operation, kind 1; MSS, kind 2, length 4), поле Data Offset — 4 бита, число 32-битных слов в заголовке; padding — нулями.
- RFC 7323 «TCP Extensions for High Performance», <https://www.rfc-editor.org/rfc/rfc7323>: Window Scale — kind 3, length 3, shift count, не больше 14; Timestamps — kind 8, length 10, TSval и TSecr по 4 байта.
- RFC 2018 «TCP Selective Acknowledgment Options», <https://www.rfc-editor.org/rfc/rfc2018>: SACK-Permitted — kind 4, length 2, только в SYN.

Формат записи опций (TLV): kind (1 байт), length (1 байт, включает kind и length), значение. Исключения: kind 0 (EOL) и kind 1 (NOP) — только один байт.

Data Offset: в 4 старших битах байта 12 TCP-заголовка, в 32-битных словах. Без опций = 5; при опциях длиной `L` байт (кратно 4) = `5 + L / 4`. Максимум опций 40 байт (Data Offset ≤ 15).

Порядок опций в этой задаче фиксирован (MSS, SACK-Permitted, Timestamps, Window Scale) — выбор этого задания, не требование RFC; RFC допускает любой порядок.

Padding нулями: RFC 793 говорит, что padding состоит из нулей, а следующий за End of Option List байт — тоже нулевой; здесь паддинг записывается kind 0 (EOL), одним байтом до кратности 4.

## Требования

- Кодирует только включённые опции (`has_*`); пустой набор → длина 0.
- Длина результата кратна 4; если итог больше 40 байт или `out_cap` меньше → `-1`.
- `tcp_data_offset(L)`: `L` не кратно 4 или `L > 40` → `-1`; иначе `5 + L / 4`.
- Window Scale — значение `wscale` > 14 не кодируется: вызывающий код ограничивает значение (RFC 7323 допускает максимум 14). Функция возвращает `-1`, если `wscale > 14`.
- SACK-Permitted кодируется как есть; ограничение «только в SYN» — ответственность вызывающего (RFC 2018), в функции не проверяется.

## Тесты (план)

- Один тест (красный стаб): все четыре опции (MSS 1460, SACK-Permitted, Timestamps `tsval = 0x01020304`, `tsecr = 0`, Window Scale 7). Эталон — 20 байт `02 04 05 b4 04 02 08 0a 01 02 03 04 00 00 00 00 03 03 07 00` (рассчитан Python-скриптом), `tcp_data_offset(20) == 10`.
- Далее (после реализации): пустой набор → 0 байт и `tcp_data_offset(0) == 5`; `out_cap` мал → `-1`; `wscale = 15` → `-1`; `tcp_data_offset(6) == -1`; `tcp_data_offset(44) == -1`.

## Запуск

```sh
cd ~/tmp/ceh-practices && make test-29-build-tcp-options-build
```
