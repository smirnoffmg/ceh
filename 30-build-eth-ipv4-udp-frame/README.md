# Задача 30. Полный кадр Ethernet → IPv4 → UDP

Итоговая сборка: один вызов даёт кадр, который можно отдать в raw-сокет или в libpcap на отправку. Это то, что собирает `scapy`/`hping3` для UDP на уровне байтов: Ethernet II поверх IPv4 поверх UDP. Задача самодостаточна: сборка UDP, IPv4 и контрольных сумм повторена здесь, а не импортируется из 26/27/07.

```c
int eth_ipv4_udp_frame_build(uint8_t *out, size_t out_cap,
                             const eth_ipv4_udp_spec_t *spec,
                             const uint8_t *payload, size_t payload_len);
```

## Раскладка

Источники:
- Ethernet II, EtherType IPv4 = `0x0800`: RFC 894 «A Standard for the Transmission of IP Datagrams over Ethernet Networks», <https://www.rfc-editor.org/rfc/rfc894>.
- IPv4 — RFC 791, <https://www.rfc-editor.org/rfc/rfc791> (см. задачу 27).
- UDP и псевдозаголовок — RFC 768, <https://www.rfc-editor.org/rfc/rfc768> (см. задачу 26).
- One's complement — RFC 1071, <https://www.rfc-editor.org/rfc/rfc1071>.

Слои по порядку:
1. Ethernet II (14 байт): dst MAC (6), src MAC (6), EtherType (2, big-endian) = `0x0800`. Порядок полей совпадает с парсером задания 01. Выдержка RFC 894 задаёт значение EtherType, но не порядок полей — порядок взят из задания 01 и обычного Ethernet II; **сверить** с IEEE 802.3, если понадобится точная формулировка.
2. IPv4 (20 байт): `0x45`, ToS 0, Total Length = 20 + UDP-длина, ident из `spec`, flags 0, fragment 0, ttl 64, protocol 17 (UDP), checksum по заголовку.
3. UDP (8 байт) + данные: порты из `spec`, Length = 8 + payload_len, checksum по псевдозаголовку (адреса из `spec`, protocol 17, UDP length), заголовку и данным; сумма 0 → `0xffff` (RFC 768).

Кадр без FCS и без добавления паддинга до минимального размера Ethernet: это забота сетевого драйвера и NIC, в этой задаче не моделируется.

## Требования

- Длина кадра = `14 + 20 + 8 + payload_len`; `out_cap` меньше → `-1`; `payload == NULL` при `payload_len > 0` → `-1`.
- Все поля из `spec` используются как есть; TTL фиксирован 64, flags и fragment offset — 0.
- Алгоритм суммы — тот же, что в задаче 05 (скопирован как `static`).

## Тесты (план)

- Один тест (красный стаб): dst MAC `00:11:22:33:44:55`, src MAC `aa:bb:cc:dd:ee:ff`, `192.168.1.10 → 192.168.1.1`, порты `40000 → 53`, ident `0x1234`, данные `"query"`. Эталон — 47 байт, рассчитан Python-скриптом; проверка длины и побайтового совпадения.
- Далее (после реализации): снять контрольные суммы IPv4 и UDP повторным расчётом `checksum16` (должен дать 0 по IP-заголовку); `out_cap = 46` → `-1`.

## Запуск

```sh
cd ~/tmp/ceh-practices && make test-30-build-eth-ipv4-udp-frame
```
