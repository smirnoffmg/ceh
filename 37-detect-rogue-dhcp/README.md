# Задача 37. Поддельный DHCP-сервер: два server identifier в OFFER

Признак атаки «rogue DHCP» (лабораторная по DHCP-спуфингу и MITM): в одной сети за короткое окно клиенты получают DHCPOFFER от двух разных серверов. Клиент выбирает один предложенный адрес, а злонамеренный сервер подменяет шлюз и DNS в выданной конфигурации. Детектор пассивно смотрит на OFFER и сравнивает идентификаторы серверов.

```c
#define DHCP_OPT_MESSAGE_TYPE 53
#define DHCP_OPT_SERVER_ID    54
#define DHCP_MSG_OFFER        2
#define ROGUE_DHCP_MAX_SERVERS 8

typedef struct {
    uint8_t server_id[4];
    long    last_seen;
} dhcp_server_t;

typedef struct {
    dhcp_server_t servers[ROGUE_DHCP_MAX_SERVERS];
    int count;
} rogue_dhcp_detector_t;

/* Разбирает область опций DHCP-сообщения (после magic cookie). Если option 53
 * == DHCP_MSG_OFFER и есть option 54 длиной 4, пишет server_id и возвращает 0;
 * иначе -1 (в том числе при обрыве TLV-цепочки). */
int dhcp_offer_server_id(const uint8_t *options, size_t len, uint8_t server_id[4]);

void rogue_dhcp_init(rogue_dhcp_detector_t *d);

/* now — внедрённое время в секундах. Возвращает 1, если в окне window_sec
 * видны >= 2 различных server identifier; 0 — иначе; -1 — таблица полна. */
int rogue_dhcp_observe_offer(rogue_dhcp_detector_t *d, const uint8_t server_id[4],
                             long now, long window_sec);
```

## Раскладка и источники

- Магическое число 99.130.83.99 перед областью опций и коды опций: RFC 2132 §2 (magic cookie), §9.6 (option 53, Message Type, длина 1; DHCPOFFER = 2), §9.7 (option 54, Server Identifier, длина 4, «the IP address of the selected server»). Проверено по rfc-editor.org.
- DHCPOFFER несёт server identifier обязательно: RFC 2131 §2 («A DHCP server always returns its own address in the 'server identifier' option») и таблица §4.3.1 (MUST для DHCPOFFER). Op у сообщений сервера — BOOTREPLY (RFC 2131 §3, §4.3.1).
- Порты: клиент получает на UDP 68, сервер принимает на 67 (RFC 2131 §4.1). Опция 54 — это IP сервера, не обязательно совпадает с IP-источником пакета (сверить для relay-агентов).
- Опции в книге: Fall & Stevens, *TCP/IP Illustrated*, т. 1, с. 239 (PDF 278), разд. 6.2 — опции DHCP, в том числе initial TTL (RFC 2132). Формат TLV-цепочки — RFC 2132 §2; pad (0) и end (255) — RFC 2132 §3.1–3.2, номера разделов сверить на rfc-editor.org (в разборе номеров не проверены дословно).

## Требования

- `dhcp_offer_server_id`: option 53 обязана быть 2 (OFFER); option 54 — длиной ровно 4. Pad (0) пропускается, end (255) завершает разбор, обрыв TLV — `-1`.
- `rogue_dhcp_observe_offer`: один server_id — тревоги нет; два различных server_id в окне — тревога на втором; тот же server_id повторно не тревога.
- Сервер, не появлявшийся дольше окна, не учитывается в подсчёте.

## Ложные срабатывания и пределы метода

- **Главная ложная тревога:** легитимная сеть с двумя DHCP-серверами (резервирование, пара серверов с разделением пула). Оба отвечают на DISCOVER, и детектор по одному признаку неотличим от атаки. Нужен список известных серверов — без него это предупреждение, не вердикт.
- Relay-агенты и несколько подсетей: OFFER от разных серверов может приходить в разные сегменты — детектор должен работать в одном широковещательном домене.
- Злонамеренный сервер, который отвечает только тем клиентам, чей DISCOVER он перехватил, и не конкурирует с легитимным, может не дать двух OFFER в одном окне.
- Пассивный наблюдатель видит OFFER только если захватывает трафик 67/68 — без SPAN-порта или на другом сегменте детектор слеп.
- Таблица на 8 серверов; переполнение возвращает -1.

## План тестов

Красный тест: два различных server identifier (192.168.1.1 и 192.168.1.66) в окне — тревога на втором. После реализации: повторный OFFER того же сервера не тревога; сервер за окном не учитывается; `dhcp_offer_server_id` на эталонных байтах (option 53 = 2, option 54 = 192.168.1.1, end 255 — байты посчитаны скриптом в `/tmp`: `35 01 02 36 04 c0 a8 01 01 ff`, с magic cookie `63 82 53 63` перед ними в полном пакете); отказ при option 53 != 2, при длине option 54 != 4 и при обрыве TLV.

## Запуск

```sh
cd ~/tmp/ceh-practices && make test-37-detect-rogue-dhcp
```
