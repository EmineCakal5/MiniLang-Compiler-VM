#include <stdio.h>
#include "codegen.h"

#define STACK_SIZE 1024

void vm_run(Bytecode *bc) {
    int stack[STACK_SIZE];
    int sp = 0;

    for (int pc = 0;; pc++) {
        Instruction in = bc->code[pc];

        switch (in.op) {
        case BC_PUSH_INT:
            stack[sp++] = in.arg;
            break;

        case BC_ADD:
            stack[sp-2] = stack[sp-2] + stack[sp-1];
            sp--;
            break;

        case BC_SUB:
            stack[sp-2] = stack[sp-2] - stack[sp-1];
            sp--;
            break;

        case BC_MUL:
            stack[sp-2] = stack[sp-2] * stack[sp-1];
            sp--;
            break;

        case BC_DIV:
            stack[sp-2] = stack[sp-2] / stack[sp-1];
            sp--;
            break;

        case BC_PRINT:
            printf("%d\n", stack[--sp]);
            break;

        case BC_HALT:
            return;
        }
    }
}

