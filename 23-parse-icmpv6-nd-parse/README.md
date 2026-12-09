# Задача 23. Разбор ICMPv6 Neighbor Solicitation / Advertisement

IPv6 не использует ARP: соответствие «IP → MAC» выясняется через Neighbor Discovery, то есть ICMPv6-сообщения 135 (Neighbor Solicitation) и 136 (Neighbor Advertisement). Для сниффера это то же, что ARP в задаче 02: кто спрашивает адрес, кто на него отвечает и каким MAC. Опции Link-Layer Address несут MAC прямо в сообщении. Задача идёт после 22 (IPv6), буфер начинается с ICMPv6-заголовка.

## Раскладка

Источники:
- RFC 4443, §2.1 «ICMPv6 Message Format» — <https://www.rfc-editor.org/rfc/rfc4443.txt>: общий заголовок — Type (1 байт), Code (1 байт), Checksum (2 байта); типы 128–255 — информационные. Сообщения Neighbor Discovery определены отдельно (RFC 4443 это допускает).
- RFC 4861, §4.3 «Neighbor Solicitation Message Format» — <https://www.rfc-editor.org/rfc/rfc4861.txt>: Type 135; после checksum — 4 байта Reserved (нули), затем Target Address (128 бит, не multicast).
- RFC 4861, §4.4 «Neighbor Advertisement Message Format»: Type 136; после checksum — байт флагов R (0x80), S (0x40), O (0x20) и 29 бит Reserved; затем Target Address (128 бит).
- RFC 4861, §4.6.1 «Link-Layer Address Option»: Type 1 — Source Link-Layer Address, Type 2 — Target Link-Layer Address; Length — в единицах по 8 октетов, включая тип и длину; далее сам адрес канального уровня.

Итоговая раскладка: NS и NA — 4 байта заголовка ICMPv6 + 4 байта (Reserved или флаги + Reserved) + 16 байт Target Address = 24 байта, затем опции с позиции 24.

## Требования

- `icmpv6_nd_parse` требует `len >= 24`, иначе `-1`.
- `type` 135 — NS, 136 — NA; другие значения → `-1`.
- Код и контрольную сумму не проверяем (валидация — вне задачи).
- Для NA: `router` = `byte[4] & 0x80`, `solicited` = `& 0x40`, `override` = `& 0x20`; для NS эти поля нули.
- `target` — 16 байт с позиции 8.
- Опции: позиция с 24; нужен минимум 2 байта заголовка опции. Длина `units = byte[1]`; `units == 0` → `-1`; `pos + units*8 > len` → `-1`.
- Опции типа 1 или 2 с `units == 1` (Ethernet, 6-байтовый адрес): заполнить `has_ll_addr = 1` и `ll_addr` из байтов `pos+2 … pos+7`. Опция типа 1/2 с другим `units` → `-1` (поддерживаем только Ethernet — это граница задачи, не требование RFC).
- Прочие опции пропускаются по длине.
- Возврат `0` при успехе, `-1` при ошибке.

## Тесты (план)

Первый тест — NS `87 00 00 00  00 00 00 00  2001:db8::1  01 01 00 11 22 33 44 55` (type 135, target 2001:db8::1, source link-layer 00:11:22:33:44:55): ожидаем `0`, `type == 135`, `target` совпадает, `has_ll_addr == 1`, `ll_addr == 00:11:22:33:44:55`. Далее: NA с флагами S и O (`88 00 …  60 00 00 00`), буфер короче 24 (`-1`), опция с `units == 0` (`-1`), опция выходит за буфер (`-1`), тип 137 (`-1`). Эталонные байты — посчитаны независимым скриптом Python.

## Запуск

```sh
cd ~/tmp/ceh-practices && make test-23-parse-icmpv6-nd-parse
```
