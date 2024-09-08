# Compiler and flags
FLAGS := gcc -ansi -pedantic -Wall -g
OFLAGS = -c -o $@
CFILES := $(wildcard source_files/*.c)
OFILES := $(patsubst source_files/%.c, %.o, $(CFILES))

# Detect OS
ifeq ($(OS),Windows_NT)
    # Windows
    DEL := del /Q
else
    # Unix-like (macOS, Linux)
    DEL := rm -f
endif

# Targets
all: $(OFILES)
	$(FLAGS) $^ -o assembler

%.o: source_files/%.c header_files/%.h
	$(FLAGS) $< $(OFLAGS)

.PHONY: clean val

clean:
	$(DEL) *.o assembler assembler.exe

val:
	valgrind --leak-check=full --track-origins=yes --show-leak-kinds=all ./assembler file1