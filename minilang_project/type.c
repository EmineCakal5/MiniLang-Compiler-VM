#include "type.h"

Type type_make(TypeKind kind) {
    Type t;
    t.kind = kind;
    return t;
}

const char* type_name(Type t) {
    switch (t.kind) {
        case TYPE_INT:    return "int";
        case TYPE_FLOAT:  return "float";
        case TYPE_STRING: return "string";
        case TYPE_BOOL:   return "bool";
        case TYPE_VOID:   return "void";
        case TYPE_ERROR:  return "error";
        default:          return "unknown";
    }
}

int type_is_numeric(Type t) {
    return (t.kind == TYPE_INT || t.kind == TYPE_FLOAT);
}

int type_equals(Type a, Type b) {
    return a.kind == b.kind;
}

