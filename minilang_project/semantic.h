#ifndef SEMANTIC_H
#define SEMANTIC_H

#include "ast.h"
#include "symbol.h"

/* Programın tamamı için semantic analysis */
int semantic_analyze(ASTNode *root);

#endif

