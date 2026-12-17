#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <stdarg.h>

#include "arena.h"
#include "err.h"

void * arena_alloc(Arena * a, unsigned long bytes) {
    Allocation alloc;
    if(!a->items) {
        const int initial_cap = 8;
        a->items = malloc(sizeof(*a->items) * initial_cap);
        a->len = 0;
        a->cap = initial_cap;
        if(!a->items) return NULL;
    }
    assert(a->items);
    if(a->len + 1 >= a->cap) {
        void * newmem;
        a->cap *= 2;
        newmem = realloc(a->items, sizeof(*a->items) * a->cap);
        if(!newmem) {
            free(a->items);
            a->items = NULL;
            a->len = 0;
            a->cap = 0;
            return NULL;
        }
        a->items = newmem;
    }
    alloc.mem = malloc(bytes);
    alloc.size = (int)bytes;
    if(!alloc.mem) return NULL;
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

char * arena_strdup(Arena * a, const char * string) {
    size_t len;
    char * newstring;
    if(!string) return NULL;
    len = strlen(string);
    newstring = arena_alloc(a, len+1);
    if(!newstring) return NULL;
    memcpy(newstring, string, len+1);
    return newstring;
}


char * arena_sprintf(Arena * a, const char * fmt, ...) {
    FILE * fp;
    va_list args;
    int count, err;
    char * buf;
    fp = tmpfile();
    if(!fp) return NULL;
    va_start(args, fmt);
    vfprintf(fp, fmt, args);
    va_end(args);
    err = fseek(fp, 0, SEEK_END);
    if(err == -1) {
        fclose(fp);
        return NULL;
    }
    count = ftell(fp);
    buf = arena_alloc(a, count+1);
    if(!buf) {
        fclose(fp);
        return NULL;
    }
    err = fseek(fp, 0, SEEK_SET);
    if(err == -1) {
        fclose(fp);
        return NULL;
    }
    fread(buf, 1, count, fp);
    buf[count] = '\0';
    fclose(fp);
    return buf;
}

