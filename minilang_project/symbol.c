#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "symbol.h"

static char *dupstr(const char *s) {
    char *p = malloc(strlen(s) + 1);
    if (!p) {
        perror("malloc");
        exit(1);
    }
    strcpy(p, s);
    return p;
}

Scope* scope_enter(Scope *current) {
    Scope *s = calloc(1, sizeof(Scope));
    if (!s) {
        perror("calloc");
        exit(1);
    }
    s->parent = current;
    return s;
}

Scope* scope_exit(Scope *current) {
    if (!current) return NULL;

    Symbol *sym = current->symbols;
    while (sym) {
        Symbol *next = sym->next;
        free(sym->name);
        free(sym);
        sym = next;
    }

    Scope *parent = current->parent;
    free(current);
    return parent;
}

int symbol_add(Scope *scope, const char *name, Type type) {
    /* Aynı scope'ta tekrar tanım var mı? */
    for (Symbol *s = scope->symbols; s; s = s->next) {
        if (strcmp(s->name, name) == 0) {
            return 0; // redeclaration
        }
    }

    Symbol *sym = calloc(1, sizeof(Symbol));
    if (!sym) {
        perror("calloc");
        exit(1);
    }

    sym->name = dupstr(name);
    sym->type = type;
    sym->next = scope->symbols;
    scope->symbols = sym;
    return 1;
}

Symbol* symbol_lookup(Scope *scope, const char *name) {
    for (Scope *sc = scope; sc; sc = sc->parent) {
        for (Symbol *s = sc->symbols; s; s = s->next) {
            if (strcmp(s->name, name) == 0) {
                return s;
            }
        }
    }
    return NULL; // bulunamadı
}

