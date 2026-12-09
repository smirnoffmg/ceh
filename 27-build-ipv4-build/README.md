# Задача 27. Сборка заголовка IPv4

Обратная задача к 03: по полям собрать 20 байт IPv4-заголовка с корректной контрольной суммой. Это внешний слой любого пакета из задач 26, 28 (через UDP), 08 (TCP) и 30 (кадр целиком). Опции не поддерживаются: `IHL = 5`.

```c
void ipv4_build_header(uint8_t out[IPV4_HEADER_LEN],
                       const uint8_t src_ip[4], const uint8_t dst_ip[4],
                       uint8_t protocol, uint16_t payload_len,
                       uint8_t ttl, uint16_t ident);
```

## Раскладка

Источник: RFC 791 «Internet Protocol», <https://www.rfc-editor.org/rfc/rfc791>, раздел «Header Format» (Figure 4). Контрольная сумма — RFC 791 («Header Checksum») и RFC 1071.

Поля по порядку (байт / биты):
- байт 0: Version (старшие 4 бита) = 4, IHL (младшие 4 бита) = 5 → `0x45`;
- байт 1: Type of Service = 0;
- байты 2–3: Total Length, u16 BE = `20 + payload_len`;
- байты 4–5: Identification, u16 BE;
- байты 6–7: Flags (3 бита, старшие) и Fragment Offset (13 бит) = 0;
- байт 8: TTL;
- байт 9: Protocol;
- байты 10–11: Header Checksum, u16 BE;
- байты 12–15: Source Address; байты 16–19: Destination Address.

Контрольная сумма (RFC 791): one's complement от суммы всех 16-битных слов заголовка, инвертированная; при расчёте поле Header Checksum равно нулю. Покрывает только заголовок, не данные.

## Требования

- Заполняет ровно 20 байт; опций и padding нет.
- Flags = 0 (DF и MF не ставятся), Fragment Offset = 0 — не фрагментированный пакет.
- Total Length = `20 + payload_len`; `payload_len > 65515` не допускается (переполнение u16) — проверка на стороне вызывающего, в README зафиксировано как ограничение.
- Алгоритм суммы — тот же, что в задаче 05 (скопирован как `static`).

## Тесты (план)

- Один тест (красный стаб): `10.0.0.1 → 10.0.0.2`, protocol 17, payload 8, ttl 64, ident `0x1c46`. Эталон `45 00 00 1c 1c 46 00 00 40 11 4a 89 0a 00 00 01 0a 00 00 02`, рассчитан Python-скриптом.
- Далее (после реализации): свойство из задачи 05 — сумма всего заголовка с полем checksum даёт `0xffff` до инверсии, то есть `checksum16` от заголовка равен `0`.

## Запуск

```sh
cd ~/tmp/ceh-practices && make test-27-build-ipv4-build
```
