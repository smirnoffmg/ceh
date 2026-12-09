# Задача 34. Адаптер «имя интерфейса → IPv4-адрес»

Нужен, чтобы утилиты из 09–11 могли взять свой адрес по имени (`en0`, `wlan0`) и не хардкодить его. Системный вызов перечисления адресов внедряется через структуру с двумя указателями на функции — аналог `getifaddrs`/`freeifaddrs`. В тестах список строится в памяти, реального вызова нет.

```c
typedef struct {
    int (*enumerate)(struct ifaddrs **ifap);
    void (*release)(struct ifaddrs *ifa);
} ifaddrs_api_t;
```

## Раскладка

Источник — man7: <https://man7.org/linux/man-pages/man3/getifaddrs.3.html>.

Проверено по странице:
- `int getifaddrs(struct ifaddrs **ifap);` — успех возвращает `0`, ошибка — `-1` и `errno`;
- `void freeifaddrs(struct ifaddrs *ifa);` — освобождает список;
- `struct ifaddrs` поля по порядку: `ifa_next`, `ifa_name` (нуль-терминированная строка), `ifa_flags`, `ifa_addr`, `ifa_netmask`, `ifa_ifu` (broadaddr/dstaddr), `ifa_data`;
- `ifa_addr` может быть `NULL` — разыменовывать нельзя (у интерфейса без адреса, в частности BSD/macOS).

Заголовок `<ifaddrs.h>` — системный, libpcap и libnet не нужны.

## Требования

- `iface_ipv4_lookup(api, ifname, out_be)`: вызвать `api->enumerate`; при `-1` — вернуть `-1`.
- Обойти список: пропускать узлы с `ifa_addr == NULL`, узлы с другим `ifa_name` и узлы, где `sa_family != AF_INET`.
- Первый подходящий узел → `*out_be = sin_addr.s_addr` (уже в сетевом порядке, не переставлять), вернуть `0`.
- Ничего не нашли → `1`.
- В любом случае, если `enumerate` вернул `0`, вызвать `api->release` ровно один раз до возврата.

## План тестов

Первый (красный) — список: `en0` с `AF_INET6`, `utun0` с `ifa_addr == NULL`, `en0` с `AF_INET` `192.168.1.5`. Ожидаем `0`, адрес `htonl(0xC0A80105)`, `release` вызван один раз. Дальше:
- имени нет в списке → `1`, `release` вызван;
- `enumerate` возвращает `-1` → `-1`, `release` не вызывается;
- несколько AF_INET на одном интерфейсе — берётся первый по списку.

## Боевая проводка на стенде (не в автотестах)

```c
static int real_enumerate(struct ifaddrs **ifap) { return getifaddrs(ifap); }
static void real_release(struct ifaddrs *ifa) { freeifaddrs(ifa); }
static const ifaddrs_api_t kReal = {real_enumerate, real_release};
```

Вызов `iface_ipv4_lookup(&kReal, "en0", &addr)` — только на изолированном стенде, где интерфейс существует. Файл с этой проводкой в автотесты не включается.

## Запуск

```sh
cd ~/tmp/ceh-practices && make test-34-sys-iface-addr-adapter
```
