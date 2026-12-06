CC=gcc
CFLAGS=-O2 -Wall
SRC=src
COMMON=$(SRC)/helpers.c $(SRC)/io.c $(SRC)/solver_human.c
TARGETS=run_solver.exe run_generator.exe

# Native build (gcc on Linux/WSL, or MinGW on Windows)
all: $(TARGETS)

run_solver.exe: $(SRC)/solver_backtrack.c $(COMMON)
	$(CC) $(CFLAGS) -o $@ $(SRC)/solver_backtrack.c $(COMMON)

run_generator.exe: $(SRC)/generator.c $(COMMON)
	$(CC) $(CFLAGS) -o $@ $(SRC)/generator.c $(COMMON)

# Windows executables cross-compiled from Linux (these are the ones committed)
windows:
	$(MAKE) CC=x86_64-w64-mingw32-gcc CFLAGS="-O2 -Wall -s -static" -B all

clean:
	rm -f $(TARGETS)

.PHONY: all windows clean
