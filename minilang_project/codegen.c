#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "codegen.h"

static void gen_node(ASTNode *n, Bytecode *bc);

/* Bytecode oluştur */
Bytecode *codegen(ASTNode *root) {
    Bytecode *bc = malloc(sizeof(Bytecode));
    bc->count = 0;
    bc->capacity = 64;
    bc->code = malloc(sizeof(Instruction) * bc->capacity);

    gen_node(root, bc);
    bytecode_emit(bc, BC_HALT, 0);
    return bc;
}

void bytecode_emit(Bytecode *bc, OpCode op, int arg) {
    if (bc->count >= bc->capacity) {
        bc->capacity *= 2;
        bc->code = realloc(bc->code, sizeof(Instruction) * bc->capacity);
    }
    bc->code[bc->count++] = (Instruction){op, arg};
}

/* AST → Bytecode */
static void gen_node(ASTNode *n, Bytecode *bc) {
    if (!n) return;

    switch (n->kind) {

    case NODE_PROGRAM:
        gen_node(n->left, bc);
        break;

    case NODE_STMT_LIST:
        gen_node(n->left, bc);
        gen_node(n->next, bc);
        break;

    case NODE_INT_LITERAL:
        bytecode_emit(bc, BC_PUSH_INT, n->ival);
        break;

    case NODE_BIN_OP:
        gen_node(n->left, bc);
        gen_node(n->right, bc);

        if (strcmp(n->op, "+") == 0) bytecode_emit(bc, BC_ADD, 0);
        else if (strcmp(n->op, "-") == 0) bytecode_emit(bc, BC_SUB, 0);
        else if (strcmp(n->op, "*") == 0) bytecode_emit(bc, BC_MUL, 0);
        else if (strcmp(n->op, "/") == 0) bytecode_emit(bc, BC_DIV, 0);
        break;

    case NODE_ASSIGN:
        gen_node(n->right, bc);
        bytecode_emit(bc, BC_STORE, 0);
        break;

    case NODE_PRINT:
        gen_node(n->left, bc);
        bytecode_emit(bc, BC_PRINT, 0);
        break;

    default:
        break;
    }
}

void bytecode_free(Bytecode *bc) {
    free(bc->code);
    free(bc);
}

