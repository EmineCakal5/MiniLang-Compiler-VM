#ifndef SYMBOL_H
#define SYMBOL_H

#include "type.h"

typedef struct Symbol {
    char *name;
    Type type;
    struct Symbol *next;
} Symbol;

typedef struct Scope {
    Symbol *symbols;
    struct Scope *parent;
} Scope;

/* Scope yönetimi */
Scope* scope_enter(Scope *current);
Scope* scope_exit(Scope *current);

/* Symbol işlemleri */
int     symbol_add(Scope *scope, const char *name, Type type);
Symbol* symbol_lookup(Scope *scope, const char *name);

#endif

