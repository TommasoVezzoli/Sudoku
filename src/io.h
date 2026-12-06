#ifndef IO_H
#define IO_H

#define N 9

typedef struct {
    int table[N][N];
} Sudoku;

void parse_file(Sudoku *sudoku, const char *filename);
void print_table(Sudoku *sudoku);
void write_to_file(Sudoku *sudoku, const char *filename);

#endif