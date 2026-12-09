# Задача 24. Разбор TLS ClientHello: имя сервера (SNI)

Почти весь HTTPS-трафик начинается с открытого ClientHello, и в нём виден пункт назначения: клиент сообщает имя хоста в расширении server_name (SNI), ещё до шифрования. Сниффер и аудит сетевого трафика извлекают отсюда, к какому сайту шёл запрос, не расшифровывая ничего. Задача разбирает только открытое сообщение: TLS record → handshake → ClientHello → extensions → server_name. Расшифровки и ключей здесь нет.

## Раскладка

Источники:
- RFC 8446, §5.1 «Record Layer» — <https://www.rfc-editor.org/rfc/rfc8446.txt>: TLSPlaintext = `ContentType type` (1 байт), `ProtocolVersion legacy_record_version` (2 байта), `uint16 length` (2 байта), далее fragment; `length` не больше 2^14. ContentType `handshake(22)`.
- RFC 8446, §4 «Handshake Protocol»: `HandshakeType msg_type` (1 байт, `client_hello(1)`), `uint24 length` (3 байта, big-endian).
- RFC 8446, §4.1.2 «Client Hello»: `legacy_version` (2 байта, 0x0303), `random` (32 байта), `legacy_session_id<0..32>` (префикс 1 байт), `cipher_suites<2..2^16-2>` (префикс 2 байта), `legacy_compression_methods<1..2^8-1>` (префикс 1 байт), `extensions<8..2^16-1>` (префикс 2 байта). Расширение: `extension_type` (2 байта), `extension_data<0..2^16-1>` (префикс 2 байта).
- RFC 6066, §3 «Server Name Indication» — <https://www.rfc-editor.org/rfc/rfc6066.txt>: `server_name` = тип расширения 0; extension_data = `ServerNameList` — `uint16` длина списка, затем `ServerName` = `NameType` (1 байт) + для `host_name(0)` — `HostName` (`uint16` длина, затем байты). Имя — ASCII без завершающей точки, DNS-имена регистронезависимы. Список не должен содержать двух имён одного типа.

`legacy_version`, `random` и cipher suites не интерпретируются — только проходятся по длине.

## Требования

- `tls_sni_parse` работает только с одной TLS-записью, целиком лежащей в буфере. Фрагментацию ClientHello по нескольким записям не поддерживаем (→ `-1`).
- Запись: `len < 5` → `-1`; `type != 22` → `-1`; `length > 2^14` → `-1`; `5 + length > len` → `-1`. Версию записи не проверяем.
- Handshake: `msg_type != 1` → `-1`; `uint24 length` должен помещаться в fragment записи, иначе `-1`.
- ClientHello: поля проходят по порядку, каждое — с проверкой границ внутри тела handshake. Если тело кончается сразу после `legacy_compression_methods` — расширений нет, результат `0` с `has_sni = 0`.
- Расширения: `extension_type` и `extension_data` — с проверкой границ. Ищем `type == 0` (server_name); остальные пропускаем.
- В `server_name`: `ServerNameList` длина должна точно совпасть с остатком `extension_data`, иначе `-1`. Берём первую запись с `NameType == 0` (host_name); её длина `HostName` от 1 до 255, байты — ASCII (`< 0x80`), иначе `-1`. Имя копируется в `hostname` с нулевым завершением.
- Без SNI: `has_sni = 0`, `hostname` пустой, возврат `0`.
- Возврат: `0` (разобрано, с SNI или без), `-1` (ошибка формата).

## Тесты (план)

Первый тест — готовая запись ClientHello из 72 байт (`16 03 01 00 43`, handshake `01 00 00 3f`, расширение server_name с именем `example.com`): ожидаем `0`, `has_sni == 1`, `hostname == "example.com"`. Далее: та же запись без расширений (`0`, `has_sni == 0`), `type != 22` (`-1`), `msg_type != 1` (`-1`), `length` записи больше буфера (`-1`), `ServerNameList` с лишними байтами (`-1`), пустое имя (`-1`), имя с байтом `0x80` (`-1`). Эталонные байты — посчитаны независимым скриптом Python.

## Запуск

```sh
cd ~/tmp/ceh-practices && make test-24-parse-tls-sni-parse
```
