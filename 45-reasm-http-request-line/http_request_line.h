#ifndef HTTP_REQUEST_LINE_H
#define HTTP_REQUEST_LINE_H

#include <stdint.h>
#include <stddef.h>

#define HTTP_MAX_HEAD    16384
#define HTTP_MAX_METHOD  16
#define HTTP_MAX_TARGET  8000
#define HTTP_MAX_VERSION 8
#define HTTP_MAX_HOST    256

typedef enum {
    HTTP_OK = 0,
    HTTP_INCOMPLETE,
    HTTP_ERR_SYNTAX,
    HTTP_ERR_NO_HOST,
    HTTP_ERR_TOO_LARGE,
} http_status_t;

typedef struct {
    char method[HTTP_MAX_METHOD + 1];
    char target[HTTP_MAX_TARGET + 1];
    char version[HTTP_MAX_VERSION + 1];
    char host[HTTP_MAX_HOST + 1];
    int  has_host;
} http_request_t;

http_status_t http_parse_request(const uint8_t *buf, size_t len, http_request_t *out);

#endif
