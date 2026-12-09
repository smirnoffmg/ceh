# Задача 25. Сборка ICMP Echo Request

То, что уходит в сеть при `ping`: ICMP-сообщение типа Echo Request (8) с идентификатором, порядковым номером и произвольной полезной нагрузкой. Ответ сопоставляется по идентификатору, номеру и возвращённым данным, поэтому полезная нагрузка должна уйти без изменений.

```c
int icmp_build_echo_request(uint8_t *out, size_t out_cap,
                            uint16_t ident, uint16_t seq,
                            const uint8_t *payload, size_t payload_len);
```

## Раскладка

Источник: RFC 792 «Internet Control Message Protocol», <https://www.rfc-editor.org/rfc/rfc792>, раздел «Echo or Echo Reply Message». Контрольная сумма — RFC 792 (ссылается на one's complement из RFC 1071, <https://www.rfc-editor.org/rfc/rfc1071>).

- байт 0: Type = 8 (Echo Request); байт 1: Code = 0;
- байты 2–3: Checksum, u16 big-endian;
- байты 4–5: Identifier, u16 big-endian;
- байты 6–7: Sequence Number, u16 big-endian;
- далее: Data — ответ (Echo Reply, type 0) обязан вернуть эти данные.

Checksum: 16-битная one's complement сумма всего ICMP-сообщения, начиная с байта Type, при нулевом поле Checksum; нечётная длина дополняется нулевым байтом (RFC 792).

## Требования

- Заголовок 8 байт, за ним `payload_len` байт данных; возвращается `8 + payload_len`.
- `out_cap < 8 + payload_len` → `-1`; `payload == NULL` при `payload_len > 0` → `-1`.
- Контрольная сумма считается по всему сообщению (заголовок + данные) и пишется в байты 2–3.
- Алгоритм суммы — тот же, что в задаче 05; здесь он скопирован как `static`.

## Тесты (план)

- Один тест (красный стаб): `ident = 0x1234`, `seq = 1`, данные `"hello"` (5 байт, нечётная длина). Эталон `08 00 a1 f8 12 34 00 01 68 65 6c 6c 6f`, длина 13. Сумма проверена: сумма всех 16-битных слов в дополнении до единицы даёт `0xffff`.
- Далее (после реализации): буфер короче сообщения → `-1`; `payload == NULL` при ненулевой длине → `-1`; пустые данные → 8 байт.

## Запуск

```sh
cd ~/tmp/ceh-practices && make test-25-build-icmp-echo-build
```
