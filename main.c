#include <stdlib.h>
#include <string.h>
#include <assert.h>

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

void * arena_alloc(Arena * a, unsigned long bytes) {
    Allocation alloc;
    alloc.mem = malloc(bytes);
    alloc.size = bytes;
    if(!alloc.mem) return NULL;
    if(!a->items) {
        const int initial_cap = 8;
        a->items = malloc(sizeof(*a->items) * initial_cap);
        a->len = 0;
        a->cap = initial_cap;
        if(!a->items) return NULL;
    }
    assert(a->items);
    if(a->len + 1 >= a->cap) {
        a->cap *= 2;
        a->items = realloc(a->items, sizeof(*a->items) * a->cap);
        if(!a->items) {
            a->len = 0;
            a->cap = 0;
            return NULL;
        }
    }
    a->items[a->len++] = alloc;
    return alloc.mem;
}

void arena_free(Arena * a) {
    int i;
    if(a->items == NULL) {
        assert(a->len == 0);
        assert(a->cap == 0);
        return;
    }
    for(i = 0; i < a->len; ++i) {
        Allocation alloc = a->items[i];
        free(alloc.mem);
    }
    free(a->items);
    a->items = NULL;
    a->len = 0;
    a->cap = 0;
}

#define vec_append(arena_ptr, vec_ptr, item) do {                       \
    assert((vec_ptr));                                                  \
    if((vec_ptr)->len + 1 >= (vec_ptr)->cap) {                          \
        (vec_ptr)->cap = ((vec_ptr)->cap * 2) + 8;                      \
        void * tmp = arena_alloc((arena_ptr), (vec_ptr)->cap * sizeof(*(vec_ptr)->items)); \
        assert(tmp);                                                    \
        if((vec_ptr)->items) {                                          \
            memcpy(tmp, (vec_ptr)->items, (vec_ptr)->len * sizeof(*(vec_ptr)->items)); \
        }                                                               \
        (vec_ptr)->items = tmp;                                         \
    }                                                                   \
    assert((vec_ptr)->items);                                           \
    (vec_ptr)->items[(vec_ptr)->len++] = item;                          \
    } while (0)


/**** TYPES ****/

typedef struct {
    char * ctx; /*text of the line it is defined on*/
    char * file;
    int line;
} SrcInfo;

typedef int TypeId;

typedef struct {
    char * name;
    TypeId type;
} Field;

typedef struct {
    Field * items;
    int len;
    int cap;
} Fields;

typedef struct {
    int bitcount;
    enum {FLOAT, INT, UINT, BOOL} type;
} Scalar;

typedef struct {
    Scalar scalar;
    Fields fields;
    Fields variants;
} Type;

typedef struct {
    Type * items;
    int len;
    int cap;
} TypeRegistry;

typedef struct Sexp Sexp;
struct Sexp {
    SrcInfo src;
    char * tok;
    Sexp * items;
    int len;
    int cap;
};

int main () {
    Arena a = {0};
    TypeRegistry r = {0};
    Type t = {0};
    arena_alloc(&a, 1024);
    vec_append(&a, &r, t);
    arena_free(&a);
    return 0;
}
