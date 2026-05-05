# Compiler Design Report
## DSL Compiler — RA2311026050196 — Sridharshan.S

---

## 1. Architecture Overview

The compiler follows the classic pipeline architecture:

```
Source (.dsl) → Lexer → Parser → AST → Semantic → IR Code
```

Each stage feeds the next, with clean module boundaries in C.

---

## 2. Module Explanation

### 2.1 Lexical Analysis (`lexer.l`)
- Built using **Flex**
- Recognizes: keywords (int, float, if, else, while, return, print, func), identifiers, integer/float literals, operators, delimiters
- Strips whitespace and single-line comments (`//`)
- Returns tokens to the Bison parser

### 2.2 Parsing (`parser.y`)
- Built using **Bison** (LALR(1) grammar)
- Grammar supports: variable declarations, assignments, arithmetic expressions, conditionals, loops, functions
- Constructs AST nodes inline using semantic actions
- Operator precedence defined: `* /` higher than `+ -`, comparisons lowest

### 2.3 AST Construction (`ast.h`, `ast.c`)
- 15 distinct node types (NODE_PROGRAM, NODE_FUNC_DEF, NODE_IF, NODE_WHILE, NODE_BINOP, etc.)
- Nodes use a union for value storage (int/float/string)
- Sibling list via `next` pointer for statement sequences
- `print_ast()` provides indented tree display
- `free_ast()` for memory cleanup

### 2.4 Semantic Analysis (`semantic.h`, `semantic.c`)
- **Symbol Table**: array-based with scope tracking
- Checks:
  - Undeclared variable usage
  - Undeclared function calls
  - Redeclaration in same scope
- Scope management with `enter_scope()` / `exit_scope()`
- Annotates ID nodes with type information

### 2.5 Intermediate Code Generation (`codegen.h`, `codegen.c`)
- Generates **Three-Address Code** (quadruples format)
- Each instruction: `(result, op, arg1, arg2)`
- Operations: `=`, `+`, `-`, `*`, `/`, `>`, `<`, `==`, `iffalse`, `goto`, `label`, `param`, `call`, `return`, `print`, `func_begin`, `func_end`
- Temporary variables: `t0, t1, t2, ...`
- Labels: `L0, L1, L2, ...`
- Output saved to `output/ir_output.txt`

---

## 3. Sample Output

### Input (`test/sample2.dsl`)
```
func add(int a, int b) {
    int sum = a + b;
    return sum;
}
int x = 5;
int y = 3;
int s = add(x, y);
print(s);
```

### Generated IR
```
add          func_begin
sum          =          a+b-temp
             return     sum
add          func_end
x            =          5
y            =          3
             param      x
             param      y
t0           call       add
s            =          t0
             print      s
```

---

## 4. DSL Grammar (BNF Summary)

```
program     ::= stmt_list
stmt        ::= decl | assign | if_stmt | while_stmt | return_stmt | print_stmt | func_def | func_call
decl        ::= type ID [= expr] ;
assign      ::= ID = expr ;
if_stmt     ::= if (cond) block [else block]
while_stmt  ::= while (cond) block
func_def    ::= func ID ([param_list]) block
expr        ::= expr op expr | ID | INT_LIT | FLOAT_LIT | func_call
cond        ::= expr relop expr
```

---

## 5. Tools Used

- **Flex 2.6+** — Lexical analyzer generator
- **GNU Bison 3.x** — Parser generator (LALR)
- **GCC** — C compiler
- **GNU Make** — Build system
- **Git / GitHub** — Version control

---

*End of Report*
