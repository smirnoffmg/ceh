# Задача 14. Разбор management-кадра 802.11 и счётчик деаутентификации

Признак из лабораторной «Беспроводные сети»: всплеск deauth-кадров с определённым reason code за короткое окно. Сначала разбор заголовка management-кадра, потом тот же, что и в задачах 12/13, детектор по счётчику и окну с внедрённым временем.

**Важно про источник фактов.** Общая структура 802.11-кадра (Frame Control, Duration/ID, Address1-3, Sequence Control, тело кадра, FCS) подтверждена по корпусу: Fall & Stevens, *TCP/IP Illustrated*, т. 1, разд. 3.5.1 «802.11 Frames», рис. 3-18 — там же про деление Frame Control на Type (2 бита) и Subtype, без точных битовых позиций в тексте раздела. Точное побитовое расположение (version/type/subtype в байте 0 Frame Control: биты 0–1 version, 2–3 type, 4–7 subtype; значение Reason Code как первых двух байт тела кадра деаутентификации) — общеизвестный факт стандарта IEEE 802.11, но **не процитирован дословно из корпуса для этой задачи**. Перед тем как доверять этому в реальном детекторе на стенде, сверьте побитовую раскладку по `tshark -V` на реальном захваченном deauth-кадре (`wlan.fc.type_subtype == 0x0c` — лабораторная «Беспроводные сети» это поле уже использует) или по тексту стандарта 802.11 §9.3.3.

```c
typedef struct {
    uint8_t  type;          // 2 бита: 0 = management
    uint8_t  subtype;        // 4 бита: 0x0C = deauthentication
    uint8_t  addr1[6];       // получатель
    uint8_t  addr2[6];       // передатчик (обычно BSSID для deauth от AP)
    uint8_t  addr3[6];       // BSSID
    uint16_t reason_code;    // только для deauth/disassoc, иначе не определено
} dot11_mgmt_header_t;

/* Разбирает первые 24 байта MAC-заголовка (без Address4/QoS/HT Control —
 * для management-кадров их нет) плюс 2 байта reason code для deauth.
 * Итого 26 байт минимум для deauth-кадра. */
int dot11_parse_mgmt(const uint8_t *buf, size_t len, dot11_mgmt_header_t *out);

#define DOT11_SUBTYPE_DEAUTH 0x0C

#define MAX_BSSIDS 8
typedef struct {
    uint8_t bssid[6];
    int     count;
    long    window_start;
} deauth_entry_t;
typedef struct {
    deauth_entry_t entries[MAX_BSSIDS];
    int count;
} deauth_detector_t;

void deauth_detector_init(deauth_detector_t *d);
/* Регистрирует один deauth-кадр для bssid в момент now; окно сбрасывается
 * так же, как в задаче 13. Возвращает 1, если после этого вызова счётчик
 * в текущем окне достиг threshold. */
int deauth_detector_observe(deauth_detector_t *d, const uint8_t bssid[6],
                             long now, long window_sec, int threshold);
```

## Требования

- `dot11_parse_mgmt`: `len < 24` → `-1`. Если `subtype == DOT11_SUBTYPE_DEAUTH`, нужно ещё 2 байта (`len < 26` → `-1`), и `reason_code` разбирается; для прочих subtype `reason_code` можно не трогать (поле не определено для не-deauth/disassoc).
- `deauth_detector_observe`: как в задаче 13 — независимые счётчики по `bssid`, окно сбрасывается по истечении `window_sec`.
- Ложное срабатывание (сформулировать явно, как в лабораторной 3 «Беспроводные сети»): точка доступа сама рассылает законный deauth по тайм-ауту неактивности клиента — по количеству кадров это неотличимо от атаки без дополнительного контекста (например, сверки с собственным логом ассоциаций). Зафиксируйте это в комментарии к тесту, а не делайте вид, что порог решает проблему полностью.

## Запуск

```sh
cd ~/tmp/ceh-practices && make test-14-detect-deauth-detect
```
