/* Минимальная обвязка для юнит-тестов — без внешних зависимостей. */
#ifndef CEH_TEST_H
#define CEH_TEST_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int ceh_failures = 0;

#define CHECK(cond)                                                         \
    do                                                                      \
    {                                                                       \
        if (!(cond))                                                        \
        {                                                                   \
            fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
            ceh_failures++;                                                 \
        }                                                                   \
    } while (0)

#define CHECK_EQ_INT(got, want)                                            \
    do                                                                     \
    {                                                                      \
        long long _g = (long long)(got);                                   \
        long long _w = (long long)(want);                                  \
        if (_g != _w)                                                      \
        {                                                                  \
            fprintf(stderr, "FAIL %s:%d: получено %lld, ожидалось %lld\n", \
                    __FILE__, __LINE__, _g, _w);                           \
            ceh_failures++;                                                \
        }                                                                  \
    } while (0)

#define CHECK_EQ_MEM(got, want, len)                                        \
    do                                                                      \
    {                                                                       \
        if (memcmp((got), (want), (len)) != 0)                              \
        {                                                                   \
            fprintf(stderr, "FAIL %s:%d: буферы не совпадают (%zu байт)\n", \
                    __FILE__, __LINE__, (size_t)(len));                     \
            ceh_failures++;                                                 \
        }                                                                   \
    } while (0)

#define RUN(test_fn)                  \
    do                                \
    {                                 \
        printf("--- %s\n", #test_fn); \
        test_fn();                    \
    } while (0)

#define TEST_MAIN_RESULT() (ceh_failures == 0 ? 0 : 1)

#endif
