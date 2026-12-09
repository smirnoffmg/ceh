# Задача 19. Разбор TCP-опций

В SYN-пакетах и на каждом сегменте TCP несёт опции: MSS, масштаб окна, SACK, метки времени. Без них не понять, сколько данных можно слать за раз, включён ли масштаб окна и какие диапазоны принял получатель. Опции — это TLV-цепочка в хвосте TCP-заголовка, и разбирать её надо осторожно: длина поля управляет границами, и ошибка в ней выводит парсер за буфер.

## Раскладка

Источники:
- RFC 793, §3.1 «Header Format», раздел Options — <https://www.rfc-editor.org/rfc/rfc793.txt>: формат «Case 1» (один байт kind) и «Case 2» (kind, length, data); длина считает и байты kind/length. Kind 0 — End of Option List, kind 1 — No-Operation, kind 2 — MSS (length 4, 16 бит).
- RFC 7323, §2.2 «Window Scale Option» — <https://www.rfc-editor.org/rfc/rfc7323.txt>: kind 3, length 3, один байт shift count.
- RFC 7323, §3.2 «TCP Timestamps Option»: kind 8, length 10, TSval (4 байта) и TSecr (4 байта).
- RFC 2018, §2 «SACK-Permitted Option» и §3 «SACK Option» — <https://www.rfc-editor.org/rfc/rfc2018.txt>: SACK-Permitted — kind 4, length 2; SACK — kind 5, длина 8n+2, n блоков по два u32 (Left Edge, Right Edge).

Области: `buf` — байты опций, т. е. от конца фиксированных 20 байт TCP-заголовка до `data_offset * 4`. Границы поля `Data Offset` и сам заголовок разбирает вызывающий код (задача 04).

## Требования

- `tcp_options_parse` проходит цепочку слева направо.
- Kind 0 (EOL) — конец разбора, остаток игнорируется. Kind 1 (NOP) — один байт, пропускается.
- Для остальных kind байт 1 — length, включает kind и length. `length < 2` → `-1`. Если `pos + length > len` → `-1`.
- Длина фиксирована по RFC: MSS = 4, WS = 3, SACK-Permitted = 2, Timestamps = 10. Несовпадение → `-1`.
- SACK: `length` должен быть `2 + 8n`, где `n` от 1 до 4 → иначе `-1`.
- Заполнить: `has_mss`/`mss`, `has_window_scale`/`window_scale` (сырой shift count, без клампа), `sack_permitted`, `sack_block_count` и `sack_blocks[]` (сырые u32 в порядке хоста), `has_timestamps`/`ts_val`/`ts_ecr`.
- Все многобайтовые поля — big-endian.
- Возврат: `0` при успехе, `-1` при ошибке.

## Тесты (план)

Первый тест — типичные SYN-опции `02 04 05 b4  01  04 02  08 0a 00 00 00 01 00 00 00 00  01  03 03 07  00`: ожидаем `mss == 1460`, `sack_permitted == 1`, `ts_val == 1`, `ts_ecr == 0`, `window_scale == 7`. Далее: EOL обрывает разбор (байты после EOL не читаются), SACK с двумя блоками, `length == 1` для MSS (`-1`), `length` выходит за буфер (`-1`), SACK с длиной `2 + 8·5` (`-1`). Эталонные байты — посчитаны независимым скриптом Python.

## Запуск

```sh
cd ~/tmp/ceh-practices && make test-19-parse-tcp-options-parse
```
