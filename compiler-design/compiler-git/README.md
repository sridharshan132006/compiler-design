# DSL Compiler — Compiler Design Project

**Student:** Sridharshan.S  
**Register Number:** RA2311026050196  
**Repository:** Compiler-Design-DSL_RA2311026050196_Sridharshan.S

---

## 📌 Project Description

A complete compiler implementation for a custom Domain-Specific Language (DSL) supporting:
- Integer and float variable declarations
- Arithmetic expressions
- If-else conditionals
- While loops
- Function definitions and calls
- Print statements

---

## 🛠 Tools & Technologies

| Tool     | Purpose                        |
|----------|-------------------------------|
| Flex     | Lexical Analysis (tokenizer)  |
| Bison    | Parsing (LALR grammar)        |
| C        | AST, Semantic, IR Code Gen    |
| GCC      | Compilation                   |
| Make     | Build automation              |

---

## 📁 Folder Structure

```
compiler/
├── src/
│   ├── lexer.l          # Flex lexer - tokenization
│   ├── parser.y         # Bison parser - grammar + AST construction
│   ├── ast.h / ast.c    # AST node definitions and builder
│   ├── semantic.h / .c  # Semantic analysis + symbol table
│   ├── codegen.h / .c   # Three-address intermediate code generation
│   └── main.c           # Compiler driver
├── test/
│   ├── sample1.dsl      # Basic arithmetic and control flow
│   └── sample2.dsl      # Functions and recursion
├── output/
│   └── ir_output.txt    # Generated IR (after running)
├── docs/
│   └── report.md        # Architecture and module explanation
├── Makefile
└── README.md
```

---

## ▶️ Steps to Run

### Prerequisites
```bash
sudo apt-get install flex bison gcc make
```

### Build
```bash
make
```

### Run
```bash
mkdir -p output
./compiler test/sample1.dsl
./compiler test/sample2.dsl
```

### Clean
```bash
make clean
```

---

## 📥 Sample Input

**File:** `test/sample1.dsl`
```
int x = 10;
int y = 20;
int result = 0;
result = x + y;
print(result);

if (result > 25) {
    int big = 1;
    print(big);
} else {
    int small = 0;
    print(small);
}
```

## 📤 Sample Output

```
=== DSL Compiler ===
Student: Sridharshan.S | Reg: RA2311026050196
File: test/sample1.dsl

=== Lexical Analysis & Parsing ===
Parsing: SUCCESS

=== AST ===
[PROGRAM]
  [VAR_DECL: int x]
    [INT: 10]
  [VAR_DECL: int y]
    [INT: 20]
  ...

=== Semantic Analysis ===
Semantic Analysis: PASSED

=== Three-Address Intermediate Code ===
RESULT               OP         ARG1                 ARG2
x                    =          10
y                    =          20
result               =          0
t0                   +          x                    y
result               =          t0
                     print      result
t1                   >          result               25
L1                   iffalse    t1
...
```

---

## 👤 Team Details

| Name           | Register No        | Role            |
|----------------|--------------------|-----------------|
| Sridharshan.S  | RA2311026050196    | Full Implementation |

---

## 🏗 Compiler Architecture

```
Source Code (.dsl)
      ↓
[Lexer - Flex]        → Tokens
      ↓
[Parser - Bison]      → Parse Tree
      ↓
[AST Construction]    → Abstract Syntax Tree
      ↓
[Semantic Analysis]   → Symbol Table + Type Checking
      ↓
[IR Code Generation]  → Three-Address Code (Quadruples)
```
