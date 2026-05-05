CC = gcc
FLEX = flex
BISON = bison
CFLAGS = -Wall -g

SRC = src
OUT = output

all: compiler

compiler: $(SRC)/parser.tab.c $(SRC)/lex.yy.c $(SRC)/ast.c $(SRC)/semantic.c $(SRC)/codegen.c $(SRC)/main.c
	$(CC) $(CFLAGS) -o compiler $^ -lfl

$(SRC)/parser.tab.c: $(SRC)/parser.y
	$(BISON) -d -o $(SRC)/parser.tab.c $(SRC)/parser.y

$(SRC)/lex.yy.c: $(SRC)/lexer.l
	$(FLEX) -o $(SRC)/lex.yy.c $(SRC)/lexer.l

clean:
	rm -f compiler $(SRC)/parser.tab.c $(SRC)/parser.tab.h $(SRC)/lex.yy.c $(OUT)/ir_output.txt

run: compiler
	mkdir -p $(OUT)
	./compiler test/sample1.dsl

.PHONY: all clean run
