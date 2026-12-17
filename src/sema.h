#ifndef SEMA_H
#define SEMA_H

#include "parser.h"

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



#endif /*SEMA_H*/

