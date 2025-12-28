CC = gcc
CFLAGS = -Wall -Wextra -g -fno-stack-protector
FLEX = flex
BISON = bison

all: minilang.exe

# =========================
# Link
# =========================
minilang.exe: parser.o lex.yy.o ast.o type.o symbol.o semantic.o codegen.o vm.o main.o
	$(CC) -o minilang.exe \
	parser.o lex.yy.o ast.o type.o symbol.o semantic.o codegen.o vm.o main.o

# =========================
# Parser
# =========================
parser.c parser.h: parser.y
	$(BISON) -d -o parser.c parser.y

parser.o: parser.c parser.h ast.h type.h
	$(CC) $(CFLAGS) -c parser.c

# =========================
# Lexer
# =========================
lex.yy.c: lexer.l parser.h ast.h
	$(FLEX) lexer.l

lex.yy.o: lex.yy.c
	$(CC) $(CFLAGS) -c lex.yy.c

# =========================
# AST
# =========================
ast.o: ast.c ast.h type.h
	$(CC) $(CFLAGS) -c ast.c

# =========================
# Type system
# =========================
type.o: type.c type.h
	$(CC) $(CFLAGS) -c type.c

# =========================
# Symbol table
# =========================
symbol.o: symbol.c symbol.h type.h
	$(CC) $(CFLAGS) -c symbol.c

# =========================
# Semantic analysis
# =========================
semantic.o: semantic.c semantic.h symbol.h type.h ast.h
	$(CC) $(CFLAGS) -c semantic.c

# =========================
# Code generation
# =========================
codegen.o: codegen.c codegen.h ast.h
	$(CC) $(CFLAGS) -c codegen.c

# =========================
# Virtual Machine
# =========================
vm.o: vm.c codegen.h
	$(CC) $(CFLAGS) -c vm.c

# =========================
# Main
# =========================
main.o: main.c ast.h semantic.h codegen.h
	$(CC) $(CFLAGS) -c main.c

# =========================
# Clean
# =========================
clean:
	-rm -f minilang minilang.exe parser.c parser.h lex.yy.c *.o 2>nul || true
	-if exist minilang.exe del /Q minilang.exe 2>nul
	-if exist minilang del /Q minilang 2>nul
	-if exist parser.c del /Q parser.c 2>nul
	-if exist parser.h del /Q parser.h 2>nul
	-if exist lex.yy.c del /Q lex.yy.c 2>nul
	-if exist *.o del /Q *.o 2>nul

