#ifndef SEMANTIC_H
#define SEMANTIC_H

#include "ast.h"

#define MAX_SYMBOLS 256

typedef struct {
    char name[64];
    char type[16];
    int  scope;
    int  is_func;
} Symbol;

typedef struct {
    Symbol table[MAX_SYMBOLS];
    int    count;
    int    current_scope;
} SymbolTable;

SymbolTable* create_symbol_table();
void         enter_scope(SymbolTable* st);
void         exit_scope(SymbolTable* st);
int          add_symbol(SymbolTable* st, const char* name, const char* type, int is_func);
Symbol*      lookup_symbol(SymbolTable* st, const char* name);
int          semantic_analyze(ASTNode* root, SymbolTable* st);

#endif
