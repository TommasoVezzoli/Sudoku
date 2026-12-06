#include "helpers.h"
#include "io.h"
#include "solver_human.h"
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define N_SOL 5

#ifdef _WIN32
    #define PATH_SEPARATOR "\\"
#else
    #define PATH_SEPARATOR "/"
#endif

// ---------------------------------------------------------------------------------------------------- //
// --- SOLVER --- //


/**
 * Function: solve_sudoku
 * ----------------------
 * Solve the Sudoku puzzle by backtracking, always branching on the empty cell
 * with the fewest candidates. A cell with no candidates ends the branch at once,
 * so grids without a solution are rejected quickly instead of being searched
 * exhaustively. Every solution found is written to its own file.
 * 
 * Parameters:
 * - sudoku: Pointer to the Sudoku structure.
 * - n_solutions: Pointer to the number of solutions.
 * - output_path: Folder where the solutions are written.
 * 
 * Returns:
 * - true once N_SOL solutions have been found,
 *   false otherwise.
 */
bool solve_sudoku(
    Sudoku *sudoku,
    int *n_solutions,
    char *output_path
) {
    int row, col, mask;

    // Update the number of solutions and save the current one if found
    if (!find_most_constrained(sudoku, &row, &col, &mask)) {
        (*n_solutions)++;
        char filename[512];

        snprintf(filename, sizeof(filename), "%s" PATH_SEPARATOR "solution%d.txt", output_path, *n_solutions);
        write_to_file(sudoku, filename);

        return *n_solutions == N_SOL;
    }
    for (int guess = 1; guess <= 9; guess++) {
        if (mask & (1 << guess)) {
            sudoku->table[row][col] = guess;
            if (solve_sudoku(sudoku, n_solutions, output_path)) {
                return true;
            }
            // Backtrack if the guess was incorrect
            sudoku->table[row][col] = 0;
        }
    }
    return false;
}


// ---------------------------------------------------------------------------------------------------- //
// --- MAIN FUNCTION --- //


/**
 * Function: main
 * --------------
 * Main function to run the Sudoku solver.
 * 
 * - Read the Sudoku from a file.
 * - Log the human-style solving steps (used as hints by the GUI).
 * - Validate it.
 * - Attempt to solve it, writing at most N_SOL solutions.
 */
int main(
    int argc,
    char *argv[]
) {

    if (argc != 4) {
        printf("Usage: %s <input_file> <output_path> <log_path>\n", argv[0]);
        return 1;
    }
    Sudoku sudoku;
    parse_file(&sudoku, argv[1]);

    Sudoku sudoku_copy;
    memcpy(&sudoku_copy, &sudoku, sizeof(Sudoku));
    SolverStats stats_copy = {0};
    solve_human(&sudoku_copy, &stats_copy, true, argv[3]);

    for (int row = 0; row < N; row++) {
        for (int col = 0; col < N; col++) {
            int num = sudoku.table[row][col];
            if (num != 0) {
                sudoku.table[row][col] = 0;
                if (!is_valid(&sudoku, num, row, col)) {
                    sudoku.table[row][col] = num;
                    printf("Invalid Sudoku\n");
                    return 0;
                }
                sudoku.table[row][col] = num;
            }
        }
    }

    int n_solutions = 0;
    solve_sudoku(&sudoku, &n_solutions, argv[2]);
    return 0;
}