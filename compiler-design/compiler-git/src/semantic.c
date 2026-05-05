#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "semantic.h"

SymbolTable* create_symbol_table() {
    SymbolTable* st = (SymbolTable*)calloc(1, sizeof(SymbolTable));
    st->current_scope = 0;
    return st;
}

void enter_scope(SymbolTable* st) { st->current_scope++; }

void exit_scope(SymbolTable* st) {
    // Remove symbols from current scope
    int i = st->count - 1;
    while(i >= 0 && st->table[i].scope == st->current_scope) {
        i--;
    }
    st->count = i + 1;
    st->current_scope--;
}

int add_symbol(SymbolTable* st, const char* name, const char* type, int is_func) {
    // Check for redeclaration in same scope
    for(int i = 0; i < st->count; i++) {
        if(strcmp(st->table[i].name, name) == 0 && st->table[i].scope == st->current_scope) {
            fprintf(stderr, "Semantic Error: Redeclaration of '%s'\n", name);
            return 0;
        }
    }
    if(st->count >= MAX_SYMBOLS) {
        fprintf(stderr, "Semantic Error: Symbol table full\n");
        return 0;
    }
    strncpy(st->table[st->count].name, name, 63);
    strncpy(st->table[st->count].type, type, 15);
    st->table[st->count].scope   = st->current_scope;
    st->table[st->count].is_func = is_func;
    st->count++;
    return 1;
}

Symbol* lookup_symbol(SymbolTable* st, const char* name) {
    for(int i = st->count - 1; i >= 0; i--) {
        if(strcmp(st->table[i].name, name) == 0) return &st->table[i];
    }
    return NULL;
}

static int analyze_node(ASTNode* node, SymbolTable* st);

static int analyze_list(ASTNode* node, SymbolTable* st) {
    while(node) {
        if(!analyze_node(node, st)) return 0;
        node = node->next;
    }
    return 1;
}

static int analyze_node(ASTNode* node, SymbolTable* st) {
    if(!node) return 1;
    switch(node->type) {
        case NODE_PROGRAM:
            return analyze_list(node->body, st);

        case NODE_FUNC_DEF:
            add_symbol(st, node->data.sval, "func", 1);
            enter_scope(st);
            analyze_list(node->left, st);   // params
            analyze_node(node->body, st);
            exit_scope(st);
            return 1;

        case NODE_PARAM:
            return add_symbol(st, node->data.sval, node->data_type, 0);

        case NODE_VAR_DECL:
            if(node->right) analyze_node(node->right, st);
            return add_symbol(st, node->data.sval, node->data_type, 0);

        case NODE_ASSIGN: {
            Symbol* s = lookup_symbol(st, node->data.sval);
            if(!s) {
                fprintf(stderr, "Semantic Error: Undeclared variable '%s'\n", node->data.sval);
                return 0;
            }
            return analyze_node(node->right, st);
        }

        case NODE_ID: {
            Symbol* s = lookup_symbol(st, node->data.sval);
            if(!s) {
                fprintf(stderr, "Semantic Error: Undeclared identifier '%s'\n", node->data.sval);
                return 0;
            }
            node->data_type = strdup(s->type);
            return 1;
        }

        case NODE_FUNC_CALL: {
            Symbol* s = lookup_symbol(st, node->data.sval);
            if(!s) {
                fprintf(stderr, "Semantic Error: Undeclared function '%s'\n", node->data.sval);
                return 0;
            }
            return analyze_list(node->left, st);
        }

        case NODE_IF:
            analyze_node(node->cond, st);
            enter_scope(st);
            analyze_node(node->then_branch, st);
            exit_scope(st);
            if(node->else_branch) {
                enter_scope(st);
                analyze_node(node->else_branch, st);
                exit_scope(st);
            }
            return 1;

        case NODE_WHILE:
            analyze_node(node->cond, st);
            enter_scope(st);
            analyze_node(node->body, st);
            exit_scope(st);
            return 1;

        case NODE_BLOCK:
            return analyze_list(node->body, st);

        case NODE_BINOP:
            return analyze_node(node->left, st) && analyze_node(node->right, st);

        case NODE_RETURN:
        case NODE_PRINT:
            return analyze_node(node->right, st);

        case NODE_INT_LIT:
        case NODE_FLOAT_LIT:
            return 1;

        default: return 1;
    }
}

int semantic_analyze(ASTNode* root, SymbolTable* st) {
    printf("\n=== Semantic Analysis ===\n");
    int ok = analyze_node(root, st);
    if(ok) printf("Semantic Analysis: PASSED\n");
    else    printf("Semantic Analysis: FAILED (errors above)\n");
    return ok;
}
