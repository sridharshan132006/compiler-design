#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "codegen.h"

IRCode* create_ir() {
    IRCode* ir = (IRCode*)calloc(1, sizeof(IRCode));
    return ir;
}

static char* new_temp(IRCode* ir) {
    char* t = (char*)malloc(16);
    sprintf(t, "t%d", ir->temp_count++);
    return t;
}

static char* new_label(IRCode* ir) {
    char* l = (char*)malloc(16);
    sprintf(l, "L%d", ir->label_count++);
    return l;
}

static void emit(IRCode* ir, const char* result, const char* op, const char* a1, const char* a2) {
    if(ir->count >= MAX_QUADS) return;
    Quad* q = &ir->quads[ir->count++];
    strncpy(q->result, result ? result : "", 63);
    strncpy(q->op,     op     ? op     : "", 7);
    strncpy(q->arg1,   a1     ? a1     : "", 63);
    strncpy(q->arg2,   a2     ? a2     : "", 63);
}

static char* gen_expr(ASTNode* node, IRCode* ir);

static char* gen_expr(ASTNode* node, IRCode* ir) {
    if(!node) return "";
    char buf[64];
    switch(node->type) {
        case NODE_INT_LIT:
            sprintf(buf, "%d", node->data.ival);
            return strdup(buf);
        case NODE_FLOAT_LIT:
            sprintf(buf, "%.2f", node->data.fval);
            return strdup(buf);
        case NODE_ID:
            return strdup(node->data.sval);
        case NODE_BINOP: {
            char* l = gen_expr(node->left, ir);
            char* r = gen_expr(node->right, ir);
            char* t = new_temp(ir);
            emit(ir, t, node->op_str, l, r);
            return t;
        }
        case NODE_FUNC_CALL: {
            // push args
            ASTNode* arg = node->left;
            int argc = 0;
            char* arg_temps[64];
            while(arg) {
                arg_temps[argc++] = gen_expr(arg, ir);
                arg = arg->next;
            }
            for(int i = 0; i < argc; i++) {
                emit(ir, "", "param", arg_temps[i], "");
            }
            char* t = new_temp(ir);
            char call_op[32];
            sprintf(call_op, "call");
            emit(ir, t, call_op, node->data.sval, "");
            return t;
        }
        default: return "";
    }
}

static void gen_stmt(ASTNode* node, IRCode* ir);

static void gen_block(ASTNode* node, IRCode* ir) {
    if(!node) return;
    if(node->type == NODE_BLOCK) {
        ASTNode* s = node->body;
        while(s) { gen_stmt(s, ir); s = s->next; }
    } else {
        gen_stmt(node, ir);
    }
}

static void gen_stmt(ASTNode* node, IRCode* ir) {
    if(!node) return;
    switch(node->type) {
        case NODE_VAR_DECL:
            if(node->right) {
                char* val = gen_expr(node->right, ir);
                emit(ir, node->data.sval, "=", val, "");
            } else {
                emit(ir, node->data.sval, "decl", node->data_type, "");
            }
            break;
        case NODE_ASSIGN: {
            char* val = gen_expr(node->right, ir);
            emit(ir, node->data.sval, "=", val, "");
            break;
        }
        case NODE_IF: {
            char* cond = gen_expr(node->cond, ir);
            char* lfalse = new_label(ir);
            char* lend   = new_label(ir);
            emit(ir, lfalse, "iffalse", cond, "");
            gen_block(node->then_branch, ir);
            if(node->else_branch) {
                emit(ir, lend, "goto", "", "");
                emit(ir, lfalse, "label", "", "");
                gen_block(node->else_branch, ir);
                emit(ir, lend, "label", "", "");
            } else {
                emit(ir, lfalse, "label", "", "");
            }
            break;
        }
        case NODE_WHILE: {
            char* lstart = new_label(ir);
            char* lend   = new_label(ir);
            emit(ir, lstart, "label", "", "");
            char* cond = gen_expr(node->cond, ir);
            emit(ir, lend, "iffalse", cond, "");
            gen_block(node->body, ir);
            emit(ir, lstart, "goto", "", "");
            emit(ir, lend, "label", "", "");
            break;
        }
        case NODE_RETURN: {
            char* val = gen_expr(node->right, ir);
            emit(ir, "", "return", val, "");
            break;
        }
        case NODE_PRINT: {
            char* val = gen_expr(node->right, ir);
            emit(ir, "", "print", val, "");
            break;
        }
        case NODE_FUNC_DEF: {
            emit(ir, node->data.sval, "func_begin", "", "");
            gen_block(node->body, ir);
            emit(ir, node->data.sval, "func_end", "", "");
            break;
        }
        case NODE_FUNC_CALL:
            gen_expr(node, ir);
            break;
        default:
            break;
    }
}

void generate_ir(ASTNode* root, IRCode* ir) {
    if(!root) return;
    ASTNode* s = root->body;
    while(s) {
        gen_stmt(s, ir);
        s = s->next;
    }
}

void print_ir(IRCode* ir) {
    printf("\n=== Three-Address Intermediate Code ===\n");
    printf("%-20s %-10s %-20s %-20s\n", "RESULT", "OP", "ARG1", "ARG2");
    printf("%-20s %-10s %-20s %-20s\n", "------", "--", "----", "----");
    for(int i = 0; i < ir->count; i++) {
        Quad* q = &ir->quads[i];
        printf("%-20s %-10s %-20s %-20s\n", q->result, q->op, q->arg1, q->arg2);
    }
}

void save_ir(IRCode* ir, const char* filename) {
    FILE* f = fopen(filename, "w");
    if(!f) return;
    fprintf(f, "RESULT               OP         ARG1                 ARG2\n");
    fprintf(f, "------               --         ----                 ----\n");
    for(int i = 0; i < ir->count; i++) {
        Quad* q = &ir->quads[i];
        fprintf(f, "%-20s %-10s %-20s %-20s\n", q->result, q->op, q->arg1, q->arg2);
    }
    fclose(f);
}
