#ifndef CEH_TODO_H
#define CEH_TODO_H

#include <stdio.h>
#include <stdlib.h>

#define TODO()                                                                 \
    do                                                                         \
    {                                                                          \
        fprintf(stderr, "TODO: не реализовано (%s:%d)\n", __FILE__, __LINE__); \
        abort();                                                               \
    } while (0)

#endif
