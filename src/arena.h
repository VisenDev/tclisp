#ifndef ARENA_H
#define ARENA_H

#include <string.h>

#include "assert.h"

/**** ARENA ****/
typedef struct {
    void * mem;
    int size;
} Allocation;

typedef struct {
    Allocation * items;
    int len;
    int cap;
} Arena;

void * arena_alloc(Arena * a, unsigned long bytes);
void arena_free(Arena * a);
char * arena_strdup(Arena * a, const char * string);

#define vec_append(arena_ptr, vec_ptr, item) do {                       \
    assert((vec_ptr));                                                  \
    if((vec_ptr)->len + 1 >= (vec_ptr)->cap) {                          \
        void * tmp;                                                     \
        (vec_ptr)->cap = ((vec_ptr)->cap * 2) + 8;                      \
        tmp = arena_alloc((arena_ptr), (vec_ptr)->cap * sizeof(*(vec_ptr)->items)); \
        assert(tmp);                                                    \
        if((vec_ptr)->items) {                                          \
            memcpy(tmp, (vec_ptr)->items, (vec_ptr)->len * sizeof(*(vec_ptr)->items)); \
        }                                                               \
        (vec_ptr)->items = tmp;                                         \
    }                                                                   \
    assert((vec_ptr)->items);                                           \
    (vec_ptr)->items[(vec_ptr)->len++] = item;                          \
    } while (0)



#endif /*ARENA_H*/

