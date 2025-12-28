#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "semantic.h"
#include "type.h"

static int error_count = 0;

/* Hata basma */
static void sem_error(const char *msg, const char *name) {
    if (name)
        fprintf(stderr, "Semantic error: %s (%s)\n", msg, name);
    else
        fprintf(stderr, "Semantic error: %s\n", msg);
    error_count++;
}

/* string -> Type */
static Type type_from_string(const char *s) {
    if (!s) return type_make(TYPE_ERROR);
    if (strcmp(s, "int") == 0)    return type_make(TYPE_INT);
    if (strcmp(s, "float") == 0)  return type_make(TYPE_FLOAT);
    if (strcmp(s, "string") == 0) return type_make(TYPE_STRING);
    return type_make(TYPE_ERROR);
}

/* AST üzerinde dolaş */
static Type analyze_node(ASTNode *n, Scope **scope);

/* Expression type check */
static Type analyze_expr(ASTNode *n, Scope **scope) {
    if (!n) return type_make(TYPE_VOID);

    switch (n->kind) {
    case NODE_INT_LITERAL:
        n->inferred_type = type_make(TYPE_INT);
        return n->inferred_type;

    case NODE_FLOAT_LITERAL:
        n->inferred_type = type_make(TYPE_FLOAT);
        return n->inferred_type;

    case NODE_STRING_LITERAL:
        n->inferred_type = type_make(TYPE_STRING);
        return n->inferred_type;

    case NODE_IDENT: {
        Symbol *sym = symbol_lookup(*scope, n->name);
        if (!sym) {
            sem_error("Undeclared variable", n->name);
            n->inferred_type = type_make(TYPE_ERROR);
        } else {
            n->inferred_type = sym->type;
        }
        return n->inferred_type;
    }

    case NODE_BIN_OP: {
        Type lt = analyze_expr(n->left, scope);
        Type rt = analyze_expr(n->right, scope);

        if (!type_is_numeric(lt) || !type_is_numeric(rt)) {
            sem_error("Binary operator requires numeric operands", n->op);
            n->inferred_type = type_make(TYPE_ERROR);
        } else if (lt.kind == TYPE_FLOAT || rt.kind == TYPE_FLOAT) {
            n->inferred_type = type_make(TYPE_FLOAT);
        } else {
            n->inferred_type = type_make(TYPE_INT);
        }
        return n->inferred_type;
    }

    case NODE_UNARY_OP: {
        Type t = analyze_expr(n->left, scope);
        if (!type_is_numeric(t)) {
            sem_error("Unary operator requires numeric operand", n->op);
            n->inferred_type = type_make(TYPE_ERROR);
        } else {
            n->inferred_type = t;
        }
        return n->inferred_type;
    }

    default:
        return analyze_node(n, scope);
    }
}

/* Statement + control flow */
static Type analyze_node(ASTNode *n, Scope **scope) {
    if (!n) return type_make(TYPE_VOID);

    switch (n->kind) {

    case NODE_PROGRAM:
        *scope = scope_enter(NULL);
        analyze_node(n->left, scope);
        *scope = scope_exit(*scope);
        break;

    case NODE_BLOCK:
        *scope = scope_enter(*scope);
        analyze_node(n->left, scope);
        *scope = scope_exit(*scope);
        break;

    case NODE_STMT_LIST:
        analyze_node(n->left, scope);
        analyze_node(n->next, scope);
        break;

    case NODE_VAR_DECL: {
        Type t = type_from_string(n->op);
        if (!symbol_add(*scope, n->name, t)) {
            sem_error("Redeclaration of variable", n->name);
        }
        if (n->left) {
            Type it = analyze_expr(n->left, scope);
            if (!type_equals(t, it)) {
                sem_error("Type mismatch in initialization", n->name);
            }
        }
        n->inferred_type = t;
        break;
    }

    case NODE_ASSIGN: {
        Type lt = analyze_expr(n->left, scope);
        Type rt = analyze_expr(n->right, scope);
        if (!type_equals(lt, rt)) {
            sem_error("Type mismatch in assignment", n->left->name);
        }
        n->inferred_type = lt;
        break;
    }

    case NODE_PRINT:
        analyze_expr(n->left, scope);
        break;

    case NODE_IF:
        analyze_expr(n->left, scope);
        analyze_node(n->right, scope);
        if (n->third)
            analyze_node(n->third, scope);
        break;

    case NODE_WHILE:
        analyze_expr(n->left, scope);
        analyze_node(n->right, scope);
        break;

    case NODE_FOR:
        *scope = scope_enter(*scope);
        if (n->left)  analyze_node(n->left, scope);
        if (n->right) analyze_expr(n->right, scope);
        if (n->third) analyze_expr(n->third, scope);
        if (n->body)  analyze_node(n->body, scope);
        *scope = scope_exit(*scope);
        break;

    default:
        analyze_expr(n, scope);
        break;
    }

    return type_make(TYPE_VOID);
}

/* Dış arayüz */
int semantic_analyze(ASTNode *root) {
    Scope *scope = NULL;
    error_count = 0;
    analyze_node(root, &scope);
    return error_count == 0;
}

