#ifndef CODEGEN_H
#define CODEGEN_H

#include "ast.h"
#include "semantic.h"

typedef struct {
    char result[64];
    char op[8];
    char arg1[64];
    char arg2[64];
} Quad;

#define MAX_QUADS 1024

typedef struct {
    Quad   quads[MAX_QUADS];
    int    count;
    int    temp_count;
    int    label_count;
} IRCode;

IRCode* create_ir();
void    generate_ir(ASTNode* root, IRCode* ir);
void    print_ir(IRCode* ir);
void    save_ir(IRCode* ir, const char* filename);

#endif
