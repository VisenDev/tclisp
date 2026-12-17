#include "arena.h"
#include "sema.h"

int main (void) {
    Arena a = {0};
    TypeRegistry r = {0};
    Type t = {0};
    arena_alloc(&a, 1024);
    vec_append(&a, &r, t);
    arena_free(&a);
    return 0;
}
