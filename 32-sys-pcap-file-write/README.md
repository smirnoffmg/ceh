# Задача 32. Запись pcap-файла

Обратная к 31: собирает savefile, который потом читает tcpdump или Wireshark. Пишем всегда little-endian и с микросекундной магией — порядок байт и разрешение времени тогда не зависят от хоста, а тест сверяет результат побайтово. Вывод — внедрённая функция `write_fn`; на стенде это `fwrite`, в тестах — память.

```c
/* Возвращает 0 при успехе, -1 при ошибке записи. */
typedef int (*write_fn)(void *sink, const uint8_t *bytes, size_t n);
```

Самодостаточность: сборка заголовков своя, из 31 ничего не линкуется и не копируется как зависимость — структуры здесь только пишутся, не читаются.

## Раскладка

Источники — те же, что в 31:
- <https://datatracker.ietf.org/doc/draft-ietf-opsawg-pcap/> — раздел 4 (файловый заголовок, 24 байта, версия 2.4, поля), раздел 5 (заголовок записи, 16 байт).
- <https://wiki.wireshark.org/Development/LibpcapFileFormat> — магия `0xa1b2c3d4` (микросекунды).
- <https://www.tcpdump.org/manpages/pcap-savefile.5.txt> — `snaplen` и `linktype`.

Файловый заголовок (24 байта): magic `d4 c3 b2 a1` (little-endian запись `0xa1b2c3d4`), version 2 и 4 (u16), thiszone 0 и sigfigs 0 (u32), snaplen (u32), network = linktype (u32). Запись: ts_sec, ts_usec, incl_len, orig_len — все u32 LE, за ними данные.

**Сверить:** linktype — нижние 16 бит поля `network` (см. задачу 31); старшие — FCS len и флаги, пишем нули. Перед сдачей сверить с `pcap-savefile(5)`.

## Требования

- `pcap_write_file_header(sink, write_bytes, snaplen, linktype)`: ровно 24 байта; `0` при успехе, `-1` если `write_bytes` вернула `-1`.
- `pcap_write_record(sink, write_bytes, ts_sec, ts_usec, data, len)`: 16 байт заголовка с `incl_len == orig_len == len`, затем `len` байт данных. Усечения по snaplen нет — это вне задачи.
- Все числа — little-endian, независимо от порядка байт хоста (побайтовая сборка, без `memcpy` структур).

## План тестов

Первый (красный) — полная побайтовая сверка: заголовок с `snaplen = 65535`, `linktype = 1`, запись `ts 1700000000.123456`, данные `de ad be ef` → ожидаемые 44 байта (эталон посчитан `python3 -I`, не вручную). Далее:
- ошибка `write_bytes` на заголовке → `-1`;
- ошибка на данных записи → `-1`;
- запись нулевой длины → 16 байт заголовка, `incl_len == 0`;
- обратная проверка: байты, записанные задачей 32, читаются задачей 31 (только вручную, в автотест не входит).

## Боевая проводка (не в автотестах)

`write_fn` поверх `fwrite(bytes, 1, n, fp) == n ? 0 : -1`. Открытие файла — вне задачи.

## Запуск

```sh
cd ~/tmp/ceh-practices && make test-32-sys-pcap-file-write
```
