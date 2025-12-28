#ifndef TYPE_H
#define TYPE_H

typedef enum {
    TYPE_INT,
    TYPE_FLOAT,
    TYPE_STRING,
    TYPE_BOOL,
    TYPE_VOID,
    TYPE_ERROR
} TypeKind;

typedef struct {
    TypeKind kind;
} Type;

Type  type_make(TypeKind kind);
const char* type_name(Type t);
int   type_is_numeric(Type t);
int   type_equals(Type a, Type b);

#endif

