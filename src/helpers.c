#include "helpers.h"
#include <stdbool.h>
#include <stdlib.h>


// ---------------------------------------------------------------------------------------------------- //
// --- HELPER FUNCTIONS --- //


/**
 * Function: find_empty
 * --------------------
 * Find an empty cell in the Sudoku grid.
 * 
 * Parameters:
 * - sudoku: Pointer to the Sudoku structure.
 * - row: Pointer for the row index.
 * - col: Pointer for the col index.
 * 
 * Returns:
 * - true if an empty cell is found,
 *   false otherwise.
 */
bool find_empty(
    Sudoku *sudoku,
    int *row,
    int *col
) {
    for(int r = 0; r < N; r++) {
        for(int c = 0; c < N; c++) {
            if(sudoku->table[r][c] == 0) {
                *row = r;
                *col = c;
                return true;
            }
        }
    }
    return false;
}


/**
 * Function: is_valid
 * ------------------
 * Check if a given number can be placed in a given cell.
 * 
 * Parameters:
 * - sudoku: Pointer to the Sudoku structure.
 * - guess: Number to be placed.
 * - row: Row index.
 * - col: Col index.
 * 
 * Returns:
 * - true if the placement is valid,
 *   false otherwise.
 */
bool is_valid(
    Sudoku *sudoku,
    int guess,
    int row,
    int col
) {

    // Check row and col
    for(int i = 0; i < N; i++) {
        if((sudoku->table[row][i] == guess) || (sudoku->table[i][col] == guess)) {
            return false;
        }
    }

    // Check the 3x3 box
    for(int r = 0; r < 3; r++) {
        for(int c = 0; c < 3; c++) {
            if(sudoku->table[(row/3)*3 + r][(col/3)*3 + c] == guess) {
                return false;
            }
        }
    }

    return true;
}



/**
 * Function: candidate_mask
 * ------------------------
 * Compute the digits that can still be placed in a cell.
 *
 * Parameters:
 * - sudoku: Pointer to the Sudoku structure.
 * - row: Row index.
 * - col: Col index.
 *
 * Returns:
 * - A bitmask where bit d (1 <= d <= 9) is set if digit d does not
 *   already appear in the cell's row, column or 3x3 box.
 */
int candidate_mask(
    Sudoku *sudoku,
    int row,
    int col
) {
    int used = 0;
    for(int i = 0; i < N; i++) {
        used |= 1 << sudoku->table[row][i];
        used |= 1 << sudoku->table[i][col];
    }
    for(int r = 0; r < 3; r++) {
        for(int c = 0; c < 3; c++) {
            used |= 1 << sudoku->table[(row/3)*3 + r][(col/3)*3 + c];
        }
    }
    return ~used & 0x3FE;
}


/**
 * Function: find_most_constrained
 * -------------------------------
 * Find the empty cell with the fewest candidates (minimum remaining values).
 * Branching on this cell keeps the backtracking search small, and a cell with
 * no candidates at all proves the current grid has no solution.
 *
 * Parameters:
 * - sudoku: Pointer to the Sudoku structure.
 * - row: Pointer for the row index.
 * - col: Pointer for the col index.
 * - mask: Pointer for the candidate bitmask of the chosen cell (0 = dead end).
 *
 * Returns:
 * - true if an empty cell is found,
 *   false if the grid is full.
 */
bool find_most_constrained(
    Sudoku *sudoku,
    int *row,
    int *col,
    int *mask
) {
    int best_count = 10;
    for(int r = 0; r < N; r++) {
        for(int c = 0; c < N; c++) {
            if(sudoku->table[r][c] != 0) continue;
            int m = candidate_mask(sudoku, r, c);
            int count = __builtin_popcount(m);
            if(count < best_count) {
                best_count = count;
                *row = r;
                *col = c;
                *mask = m;
                if(count <= 1) return true;
            }
        }
    }
    return best_count < 10;
}
