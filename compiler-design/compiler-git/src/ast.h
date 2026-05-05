#ifndef AST_H
#define AST_H

typedef enum {
    NODE_PROGRAM,
    NODE_FUNC_DEF,
    NODE_PARAM,
    NODE_BLOCK,
    NODE_VAR_DECL,
    NODE_ASSIGN,
    NODE_IF,
    NODE_WHILE,
    NODE_RETURN,
    NODE_PRINT,
    NODE_BINOP,
    NODE_INT_LIT,
    NODE_FLOAT_LIT,
    NODE_ID,
    NODE_FUNC_CALL,
    NODE_ARG_LIST
} NodeType;

typedef struct ASTNode {
    NodeType type;
    union {
        int   ival;
        float fval;
        char* sval;
    } data;
    char op;
    char* op_str;
    struct ASTNode* left;
    struct ASTNode* right;
    struct ASTNode* cond;
    struct ASTNode* then_branch;
    struct ASTNode* else_branch;
    struct ASTNode* body;
    struct ASTNode* next;   /* sibling list */
    char* data_type;
} ASTNode;

ASTNode* new_node(NodeType type);
ASTNode* new_int_lit(int val);
ASTNode* new_float_lit(float val);
ASTNode* new_id(char* name);
ASTNode* new_binop(char* op, ASTNode* l, ASTNode* r);
ASTNode* new_assign(char* name, ASTNode* expr);
ASTNode* new_var_decl(char* type, char* name, ASTNode* init);
ASTNode* new_if(ASTNode* cond, ASTNode* then_b, ASTNode* else_b);
ASTNode* new_while(ASTNode* cond, ASTNode* body);
ASTNode* new_return(ASTNode* expr);
ASTNode* new_print(ASTNode* expr);
ASTNode* new_func_def(char* name, ASTNode* params, ASTNode* body);
ASTNode* new_func_call(char* name, ASTNode* args);
ASTNode* new_program(ASTNode* stmts);

void print_ast(ASTNode* node, int depth);
void free_ast(ASTNode* node);

#endif
