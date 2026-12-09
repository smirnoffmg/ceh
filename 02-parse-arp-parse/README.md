# Задача 02. Разбор ARP-пакета

Формат из Comer, _Internetworking with TCP/IP_, т. 1, разд. 5.12 «ARP Protocol Format» (уже процитирован в вольте,
`CISSP — Домен 4. Сниффинг и подмена — лабораторные.md`): HARDWARE TYPE, PROTOCOL TYPE, HLEN, PLEN, OPERATION, SENDER HA,
SENDER IP, TARGET HA, TARGET IP.

Для Ethernet+IPv4 (единственный случай здесь) — HTYPE=1, PTYPE=0x0800, HLEN=6, PLEN=4, пакет фиксированной длины 28 байт
после Ethernet-заголовка.

```c
typedef struct {
    uint16_t htype;
    uint16_t ptype;
    uint8_t  hlen;
    uint8_t  plen;
    uint16_t oper;        // 1 = request, 2 = reply
    uint8_t  sender_ha[6];
    uint8_t  sender_ip[4];
    uint8_t  target_ha[6];
    uint8_t  target_ip[4];
} arp_packet_t;

int arp_parse(const uint8_t *buf, size_t len, arp_packet_t *out);
```

## Требования

- Разбирает 28 байт ARP-сообщения по полям выше (все многобайтовые поля — big-endian).
- `len < 28` → `-1`.
- В ARP-запросе (`oper == 1`) `target_ha` обычно нулевой — это не ошибка формата, парсер просто копирует, что есть.
- Отдельно разобрать gratuitous ARP в строгом смысле (Fall & Stevens, _TCP/IP Illustrated_, т. 1,
  разд. 4.8 «Gratuitous ARP and Address Conflict Detection»): ответ, где `sender_ip == target_ip`, — узел объявляет
  собственный адрес, не отвечая на чей-то запрос. Это НЕ то же самое, что подделанный ответ `arpspoof` из задачи 06:
  там `sender_ip` — настоящий IP шлюза или жертвы, а подделан только `sender_ha`. Отличить подделку от легитимного
  ответа по одному пакету нельзя — нужно сопоставлять с предыдущими ответами для того же IP (это и есть задача 12).

## Пример

Границы полей: `HTYPE(2) PTYPE(2) HLEN(1) PLEN(1) OPER(2) SENDER_HA(6) SENDER_IP(4) TARGET_HA(6) TARGET_IP(4)` — ровно 28 байт.

## Тесты

Тесты в `arp_parse_test.c` уже написаны (включая gratuitous ARP) и падают. Задача — реализовать `arp_parse`, не трогая тест.
Если нужен пакет с реального стенда вместо байтов из теста — `tcpdump -i eth0 arp -xx -c 1`.

## Запуск

```sh
cd ~/tmp/ceh-practices && make test-02-parse-arp-parse
```
