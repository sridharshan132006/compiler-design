#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

ASTNode* new_node(NodeType type) {
    ASTNode* n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = type;
    return n;
}

ASTNode* new_int_lit(int val) {
    ASTNode* n = new_node(NODE_INT_LIT);
    n->data.ival = val;
    n->data_type = "int";
    return n;
}

ASTNode* new_float_lit(float val) {
    ASTNode* n = new_node(NODE_FLOAT_LIT);
    n->data.fval = val;
    n->data_type = "float";
    return n;
}

ASTNode* new_id(char* name) {
    ASTNode* n = new_node(NODE_ID);
    n->data.sval = strdup(name);
    return n;
}

ASTNode* new_binop(char* op, ASTNode* l, ASTNode* r) {
    ASTNode* n = new_node(NODE_BINOP);
    n->op_str = strdup(op);
    n->left = l;
    n->right = r;
    return n;
}

ASTNode* new_assign(char* name, ASTNode* expr) {
    ASTNode* n = new_node(NODE_ASSIGN);
    n->data.sval = strdup(name);
    n->right = expr;
    return n;
}

ASTNode* new_var_decl(char* type, char* name, ASTNode* init) {
    ASTNode* n = new_node(NODE_VAR_DECL);
    n->data_type = strdup(type);
    n->data.sval = strdup(name);
    n->right = init;
    return n;
}

ASTNode* new_if(ASTNode* cond, ASTNode* then_b, ASTNode* else_b) {
    ASTNode* n = new_node(NODE_IF);
    n->cond = cond;
    n->then_branch = then_b;
    n->else_branch = else_b;
    return n;
}

ASTNode* new_while(ASTNode* cond, ASTNode* body) {
    ASTNode* n = new_node(NODE_WHILE);
    n->cond = cond;
    n->body = body;
    return n;
}

ASTNode* new_return(ASTNode* expr) {
    ASTNode* n = new_node(NODE_RETURN);
    n->right = expr;
    return n;
}

ASTNode* new_print(ASTNode* expr) {
    ASTNode* n = new_node(NODE_PRINT);
    n->right = expr;
    return n;
}

ASTNode* new_func_def(char* name, ASTNode* params, ASTNode* body) {
    ASTNode* n = new_node(NODE_FUNC_DEF);
    n->data.sval = strdup(name);
    n->left = params;
    n->body = body;
    return n;
}

ASTNode* new_func_call(char* name, ASTNode* args) {
    ASTNode* n = new_node(NODE_FUNC_CALL);
    n->data.sval = strdup(name);
    n->left = args;
    return n;
}

ASTNode* new_program(ASTNode* stmts) {
    ASTNode* n = new_node(NODE_PROGRAM);
    n->body = stmts;
    return n;
}

static void indent(int d) {
    for(int i=0;i<d;i++) printf("  ");
}

void print_ast(ASTNode* node, int depth) {
    if(!node) return;
    indent(depth);
    switch(node->type) {
        case NODE_PROGRAM:   printf("[PROGRAM]\n"); print_ast(node->body, depth+1); break;
        case NODE_FUNC_DEF:  printf("[FUNC_DEF: %s]\n", node->data.sval);
                             print_ast(node->left, depth+1);
                             print_ast(node->body, depth+1); break;
        case NODE_VAR_DECL:  printf("[VAR_DECL: %s %s]\n", node->data_type, node->data.sval);
                             print_ast(node->right, depth+1); break;
        case NODE_ASSIGN:    printf("[ASSIGN: %s]\n", node->data.sval);
                             print_ast(node->right, depth+1); break;
        case NODE_IF:        printf("[IF]\n");
                             indent(depth+1); printf("COND:\n"); print_ast(node->cond, depth+2);
                             indent(depth+1); printf("THEN:\n"); print_ast(node->then_branch, depth+2);
                             if(node->else_branch){ indent(depth+1); printf("ELSE:\n"); print_ast(node->else_branch, depth+2); }
                             break;
        case NODE_WHILE:     printf("[WHILE]\n");
                             indent(depth+1); printf("COND:\n"); print_ast(node->cond, depth+2);
                             indent(depth+1); printf("BODY:\n"); print_ast(node->body, depth+2); break;
        case NODE_RETURN:    printf("[RETURN]\n"); print_ast(node->right, depth+1); break;
        case NODE_PRINT:     printf("[PRINT]\n"); print_ast(node->right, depth+1); break;
        case NODE_BINOP:     printf("[BINOP: %s]\n", node->op_str);
                             print_ast(node->left, depth+1);
                             print_ast(node->right, depth+1); break;
        case NODE_INT_LIT:   printf("[INT: %d]\n", node->data.ival); break;
        case NODE_FLOAT_LIT: printf("[FLOAT: %.2f]\n", node->data.fval); break;
        case NODE_ID:        printf("[ID: %s]\n", node->data.sval); break;
        case NODE_FUNC_CALL: printf("[CALL: %s]\n", node->data.sval);
                             print_ast(node->left, depth+1); break;
        default:             printf("[NODE]\n"); break;
    }
    print_ast(node->next, depth);
}

void free_ast(ASTNode* node) {
    if(!node) return;
    free_ast(node->left);
    free_ast(node->right);
    free_ast(node->cond);
    free_ast(node->then_branch);
    free_ast(node->else_branch);
    free_ast(node->body);
    free_ast(node->next);
    free(node);
}
