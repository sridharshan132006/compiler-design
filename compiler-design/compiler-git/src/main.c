#include <stdio.h>
#include <stdlib.h>
#include "ast.h"
#include "semantic.h"
#include "codegen.h"

extern FILE* yyin;
extern ASTNode* ast_root;
int yyparse();

int main(int argc, char** argv) {
    if(argc < 2) {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    yyin = fopen(argv[1], "r");
    if(!yyin) {
        fprintf(stderr, "Cannot open file: %s\n", argv[1]);
        return 1;
    }

    printf("=== DSL Compiler ===\n");
    printf("Student: Sridharshan.S | Reg: RA2311026050196\n");
    printf("File: %s\n\n", argv[1]);

    printf("=== Lexical Analysis & Parsing ===\n");
    if(yyparse() != 0) {
        fprintf(stderr, "Parsing failed.\n");
        fclose(yyin);
        return 1;
    }
    printf("Parsing: SUCCESS\n");
    fclose(yyin);

    printf("\n=== AST ===\n");
    print_ast(ast_root, 0);

    SymbolTable* st = create_symbol_table();
    int sem_ok = semantic_analyze(ast_root, st);

    IRCode* ir = create_ir();
    generate_ir(ast_root, ir);
    print_ir(ir);

    // Save IR to output
    save_ir(ir, "output/ir_output.txt");
    printf("\nIR saved to output/ir_output.txt\n");

    free_ast(ast_root);
    free(st);
    free(ir);
    return sem_ok ? 0 : 1;
}
