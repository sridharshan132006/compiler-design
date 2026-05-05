%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

extern int yylex();
extern int line_num;
void yyerror(const char* s);

ASTNode* ast_root = NULL;
%}

%union {
    int   ival;
    float fval;
    char* sval;
    struct ASTNode* node;
}

%token <ival> INT_LIT
%token <fval> FLOAT_LIT
%token <sval> ID
%token INT FLOAT IF ELSE WHILE RETURN PRINT FUNC
%token EQ NEQ LEQ GEQ LT GT ASSIGN
%token PLUS MINUS MUL DIV
%token LPAREN RPAREN LBRACE RBRACE SEMI COMMA

%type <node> program stmt_list stmt expr cond block
%type <node> decl assign if_stmt while_stmt return_stmt print_stmt
%type <node> func_def param_list param arg_list func_call

%left PLUS MINUS
%left MUL DIV
%nonassoc LT GT LEQ GEQ EQ NEQ

%%

program:
    stmt_list   { ast_root = new_program($1); }
    ;

stmt_list:
    stmt_list stmt  { 
        ASTNode* t = $1;
        if(t == NULL) { $$ = $2; }
        else {
            ASTNode* cur = t;
            while(cur->next) cur = cur->next;
            cur->next = $2;
            $$ = t;
        }
    }
    | /* empty */   { $$ = NULL; }
    ;

stmt:
    decl        { $$ = $1; }
    | assign    { $$ = $1; }
    | if_stmt   { $$ = $1; }
    | while_stmt { $$ = $1; }
    | return_stmt { $$ = $1; }
    | print_stmt  { $$ = $1; }
    | func_def    { $$ = $1; }
    | func_call SEMI { $$ = $1; }
    ;

decl:
    INT ID SEMI             { $$ = new_var_decl("int", $2, NULL); }
    | FLOAT ID SEMI         { $$ = new_var_decl("float", $2, NULL); }
    | INT ID ASSIGN expr SEMI   { $$ = new_var_decl("int", $2, $4); }
    | FLOAT ID ASSIGN expr SEMI { $$ = new_var_decl("float", $2, $4); }
    ;

assign:
    ID ASSIGN expr SEMI     { $$ = new_assign($1, $3); }
    ;

if_stmt:
    IF LPAREN cond RPAREN block             { $$ = new_if($3, $5, NULL); }
    | IF LPAREN cond RPAREN block ELSE block { $$ = new_if($3, $5, $7); }
    ;

while_stmt:
    WHILE LPAREN cond RPAREN block  { $$ = new_while($3, $5); }
    ;

return_stmt:
    RETURN expr SEMI    { $$ = new_return($2); }
    | RETURN SEMI       { $$ = new_return(NULL); }
    ;

print_stmt:
    PRINT LPAREN expr RPAREN SEMI  { $$ = new_print($3); }
    ;

func_def:
    FUNC ID LPAREN param_list RPAREN block  { $$ = new_func_def($2, $4, $6); }
    | FUNC ID LPAREN RPAREN block           { $$ = new_func_def($2, NULL, $5); }
    ;

param_list:
    param_list COMMA param  { 
        ASTNode* t = $1;
        ASTNode* cur = t;
        while(cur->next) cur = cur->next;
        cur->next = $3;
        $$ = t;
    }
    | param     { $$ = $1; }
    ;

param:
    INT ID      { ASTNode* n = new_node(NODE_PARAM); n->data_type = "int"; n->data.sval = $2; $$ = n; }
    | FLOAT ID  { ASTNode* n = new_node(NODE_PARAM); n->data_type = "float"; n->data.sval = $2; $$ = n; }
    ;

func_call:
    ID LPAREN arg_list RPAREN   { $$ = new_func_call($1, $3); }
    | ID LPAREN RPAREN          { $$ = new_func_call($1, NULL); }
    ;

arg_list:
    arg_list COMMA expr {
        ASTNode* t = $1;
        ASTNode* cur = t;
        while(cur->next) cur = cur->next;
        cur->next = $3;
        $$ = t;
    }
    | expr  { $$ = $1; }
    ;

block:
    LBRACE stmt_list RBRACE { ASTNode* n = new_node(NODE_BLOCK); n->body = $2; $$ = n; }
    ;

cond:
    expr EQ  expr   { $$ = new_binop("==", $1, $3); }
    | expr NEQ expr { $$ = new_binop("!=", $1, $3); }
    | expr LT  expr { $$ = new_binop("<",  $1, $3); }
    | expr GT  expr { $$ = new_binop(">",  $1, $3); }
    | expr LEQ expr { $$ = new_binop("<=", $1, $3); }
    | expr GEQ expr { $$ = new_binop(">=", $1, $3); }
    ;

expr:
    expr PLUS  expr { $$ = new_binop("+", $1, $3); }
    | expr MINUS expr { $$ = new_binop("-", $1, $3); }
    | expr MUL   expr { $$ = new_binop("*", $1, $3); }
    | expr DIV   expr { $$ = new_binop("/", $1, $3); }
    | LPAREN expr RPAREN { $$ = $2; }
    | INT_LIT   { $$ = new_int_lit($1); }
    | FLOAT_LIT { $$ = new_float_lit($1); }
    | ID        { $$ = new_id($1); }
    | func_call { $$ = $1; }
    ;

%%

void yyerror(const char* s) {
    fprintf(stderr, "Parse Error at line %d: %s\n", line_num, s);
}
