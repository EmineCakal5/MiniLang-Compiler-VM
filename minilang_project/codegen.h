#ifndef CODEGEN_H
#define CODEGEN_H

#include "ast.h"

/* Bytecode instruction set */
typedef enum {
    BC_PUSH_INT,
    BC_PUSH_FLOAT,
    BC_LOAD,
    BC_STORE,
    BC_ADD,
    BC_SUB,
    BC_MUL,
    BC_DIV,
    BC_PRINT,
    BC_HALT
} OpCode;

typedef struct {
    OpCode op;
    int arg;
} Instruction;

typedef struct {
    Instruction *code;
    int count;
    int capacity;
} Bytecode;

Bytecode *codegen(ASTNode *root);
void bytecode_emit(Bytecode *bc, OpCode op, int arg);
void bytecode_free(Bytecode *bc);
void vm_run(Bytecode *bc);

#endif

