#include <stdio.h>
#include <stdlib.h>

#include "ast.h"
#include "semantic.h"
#include "codegen.h"

/* Bison / Flex */
extern int yylineno;
extern int yyparse();
extern FILE *yyin;
extern ASTNode *root;

int main(int argc, char **argv) {
    printf("MiniLang Compiler\n");

    /* Open input file if provided */
    if (argc > 1) {
        yyin = fopen(argv[1], "r");
        if (!yyin) {
            fprintf(stderr, "Error: Cannot open file '%s'\n", argv[1]);
            return 1;
        }
    } else {
        yyin = stdin;
        printf("Reading from stdin (or provide a filename)\n");
    }

    /* Parse */
    if (yyparse() != 0) {
        fprintf(stderr, "Parsing failed.\n");
        if (argc > 1) fclose(yyin);
        return 1;
    }

    if (argc > 1) {
        fclose(yyin);
    }

    /* AST çıktısı (istersen kapatabilirsin) */
    printf("\n=== AST ===\n");
    ast_print(root, 0);

    /* Semantic Analysis */
    if (!semantic_analyze(root)) {
        fprintf(stderr, "\nSemantic analysis failed.\n");
        return 1;
    }

    /* Code Generation */
    Bytecode *bc = codegen(root);

    /* Execute */
    printf("\n=== Program Output ===\n");
    vm_run(bc);

    /* Cleanup */
    bytecode_free(bc);

    return 0;
}

