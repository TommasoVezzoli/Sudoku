#include "helpers.h"
#include "io.h"
#include "solver_human.h"
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ATTEMPTS 1000

#ifdef _WIN32
    #define PATH_SEPARATOR "\\"
#else
    #define PATH_SEPARATOR "/"
#endif


/******************************************************************************
 * Random Transformations
 * These preserve Sudoku validity if applied to a fully solved Sudoku.
 * If applied to a partially filled puzzle, they still produce a puzzle with
 * the same solutions (not violating constraints), but some transformations
 * might be less impactful if many cells are still empty.
 ******************************************************************************/

/**
 * Function: permute_digits
 * ------------------------
 * Randomly permutes the digits 1 through 9 in a solved or partially solved Sudoku grid.
 * This transformation replaces each digit with another unique digit, preserving 
 * the Sudoku's validity and solution properties.
 *
 * Parameters:
 * - sudoku: Pointer to the Sudoku grid to be transformed.
 */
void permute_digits(Sudoku *sudoku) {
    int map[10];
    for(int d = 1; d <= 9; d++) {
        map[d] = d;
    }

    // Shuffle the map array and apply it to the Sudoku grid
    for(int d = 9; d >= 2; d--) {
        int randIndex = rand() % d + 1;
        int temp = map[d];
        map[d] = map[randIndex];
        map[randIndex] = temp;
    }
    for(int r = 0; r < 9; r++) {
        for(int c = 0; c < 9; c++) {
            int oldVal = sudoku->table[r][c];
            if(oldVal != 0) {
                sudoku->table[r][c] = map[oldVal];
            }
        }
    }
}


/**
 * Function: swap_row_bands
 * ------------------------
 * Swaps two entire row bands in the Sudoku grid. A row band consists of three 
 * consecutive rows (e.g. 0–2, 3–5, or 6–8).
 *
 * Parameters:
 * - sudoku: Pointer to the Sudoku grid to be transformed.
 * - bandA: Index of the first row band to swap (0–2).
 * - bandB: Index of the second row band to swap (0–2).
 */
void swap_row_bands(
    Sudoku *sudoku,
    int bandA,
    int bandB
) {
    if(bandA == bandB) return;

    for(int offset = 0; offset < 3; offset++) {
        int row1 = bandA*3 + offset;
        int row2 = bandB*3 + offset;
        for(int col = 0; col < 9; col++) {
            int temp = sudoku->table[row1][col];
            sudoku->table[row1][col] = sudoku->table[row2][col];
            sudoku->table[row2][col] = temp;
        }
    }
}


/**
 * Function: swap_col_bands
 * ------------------------
 * Swaps two entire column bands in the Sudoku grid. A column band consists of three 
 * consecutive columns (e.g. 0–2, 3–5, or 6–8).
 *
 * Parameters:
 * - sudoku: Pointer to the Sudoku grid to be transformed.
 * - bandA: Index of the first column band to swap (0–2).
 * - bandB: Index of the second column band to swap (0–2).
 */
void swap_col_bands(
    Sudoku *sudoku,
    int bandA,
    int bandB
) {
    if(bandA == bandB) return;

    for(int offset = 0; offset < 3; offset++) {
        int col1 = bandA*3 + offset;
        int col2 = bandB*3 + offset;
        for(int row = 0; row < 9; row++) {
            int temp = sudoku->table[row][col1];
            sudoku->table[row][col1] = sudoku->table[row][col2];
            sudoku->table[row][col2] = temp;
        }
    }
}


/**
 * Function: rotate_sudoku
 * ------------------------
 * Rotates the Sudoku grid by the specified angle: 90, 180, or 270 degrees.
 * The rotation changes the positions of the digits in the grid while preserving the Sudoku's solution properties.

 * Parameters:
 * - sudoku: Pointer to the Sudoku grid to be rotated.
 * - angle: The angle by which the Sudoku grid should be rotated (90, 180, or 270 degrees).
 */
void rotate_sudoku(
    Sudoku *sudoku,
    int angle
) {

    Sudoku temp = *sudoku;
    if(angle == 90) {
        for(int r = 0; r < 9; r++) {
            for(int c = 0; c < 9; c++) {
                sudoku->table[c][8 - r] = temp.table[r][c];
            }
        }
    } else if(angle == 180) {
        for(int r = 0; r < 9; r++) {
            for(int c = 0; c < 9; c++) {
                sudoku->table[8 - r][8 - c] = temp.table[r][c];
            }
        }
    } else if(angle == 270) {
        for(int r = 0; r < 9; r++) {
            for(int c = 0; c < 9; c++) {
                sudoku->table[8 - c][r] = temp.table[r][c];
            }
        }
    }
}


/**
 * Function: reflect_sudoku
 * -------------------------
 * Reflects the Sudoku grid along the specified axis: horizontal (H) or vertical (V).
 * This transformation adjusts the positions of the digits while preserving the solution properties.

 * Parameters:
 * - sudoku: Pointer to the Sudoku grid to be reflected.
 * - axis: The axis of reflection ('H' for horizontal, 'V' for vertical).
 */
void reflect_sudoku(
    Sudoku *sudoku,
    char axis
) {

    Sudoku temp = *sudoku;
    if(axis == 'H') {
        for(int r = 0; r < 9; r++) {
            for(int c = 0; c < 9; c++) {
                sudoku->table[r][8 - c] = temp.table[r][c];
            }
        }
    } else if(axis == 'V') {
        for(int r = 0; r < 9; r++) {
            for(int c = 0; c < 9; c++) {
                sudoku->table[8 - r][c] = temp.table[r][c];
            }
        }
    }
}


/**
 * Function: random_transformations
 * --------------------------------
 * Applies a series of random transformations to the Sudoku grid to ensure variability while preserving
 * the Sudoku's validity and solution properties.
 * The transformations include:
 * 1. Permuting digits 1 through 9.
 * 2. Swapping row bands.
 * 3. Swapping column bands.
 * 4. Rotation or reflection of the grid.
 *
 * Parameters:
 * - sudoku: Pointer to the Sudoku grid to be transformed.
 */
void random_transformations(Sudoku *sudoku) {

    // Permute digits
    permute_digits(sudoku);

    // Swap row and column bands randomly twice
    int bandA = rand() % 3;
    int bandB = rand() % 3;
    swap_row_bands(sudoku, bandA, bandB);
    bandA = rand() % 3;
    bandB = rand() % 3;
    swap_row_bands(sudoku, bandA, bandB);
    bandA = rand() % 3;
    bandB = rand() % 3;
    swap_col_bands(sudoku, bandA, bandB);
    bandA = rand() % 3;
    bandB = rand() % 3;
    swap_col_bands(sudoku, bandA, bandB);

    // Rotate or reflect the grid
    int transform = rand() % 5;
    if(transform < 3) {
        rotate_sudoku(sudoku, (transform + 1) * 90);
    } else {
        reflect_sudoku(sudoku, (transform == 3) ? 'H' : 'V');
    }
}


// ---------------------------------------------------------------------------------------------------- //
// --- UNIQUE SOLUTION CHECKER --- //


/**
 * Function: count_solutions_recursive
 * -----------------------------------
 * Helper function that recursively counts the solutions of a Sudoku puzzle by
 * backtracking on the most constrained empty cell, stopping as soon as `limit`
 * solutions have been found. The grid is restored before returning.
 *
 * Parameters:
 * - sudoku: Pointer to the Sudoku grid.
 * - limit: Maximum number of solutions to look for.
 *
 * Returns:
 * - The number of solutions found (at most `limit`).
 */
static int count_solutions_recursive(
    Sudoku *sudoku,
    int limit
) {
    int row, col, mask;
    if(!find_most_constrained(sudoku, &row, &col, &mask)) {
        return 1;
    }

    int found = 0;
    for(int guess = 1; guess <= 9 && found < limit; guess++) {
        if(mask & (1 << guess)) {
            sudoku->table[row][col] = guess;
            found += count_solutions_recursive(sudoku, limit - found);
        }
    }
    sudoku->table[row][col] = 0;
    return found;
}


/**
 * Function: count_solutions
 * -------------------------
 * Count the solutions of a Sudoku puzzle, up to a limit, without modifying it.
 * A limit of 2 is enough to decide whether the solution is unique.
 *
 * Parameters:
 * - sudoku: Pointer to the Sudoku grid.
 * - limit: Maximum number of solutions to look for.
 *
 * Returns:
 * - The number of solutions found (at most `limit`).
 */
int count_solutions(
    Sudoku *sudoku,
    int limit
) {
    Sudoku copy = *sudoku;
    return count_solutions_recursive(&copy, limit);
}


// ---------------------------------------------------------------------------------------------------- //
// --- VALID GRID GENERATOR --- //


/**
 * Function: fill_grid
 * -------------------
 * Fill the empty cells of a grid with a random valid completion, trying the
 * candidates of the most constrained cell in a random order.
 *
 * Parameters:
 * - sudoku: Pointer to the Sudoku structure to be filled.
 *
 * Returns:
 * - true if the grid was completed, false if it has no completion.
 */
static bool fill_grid(Sudoku *sudoku) {
    int row, col, mask;
    if(!find_most_constrained(sudoku, &row, &col, &mask)) {
        return true;
    }

    int digits[9];
    for(int i = 0; i < 9; i++) digits[i] = i + 1;
    for(int i = 8; i > 0; i--) {
        int j = rand() % (i + 1);
        int tmp = digits[i];
        digits[i] = digits[j];
        digits[j] = tmp;
    }

    for(int i = 0; i < 9; i++) {
        if(mask & (1 << digits[i])) {
            sudoku->table[row][col] = digits[i];
            if(fill_grid(sudoku)) return true;
        }
    }
    sudoku->table[row][col] = 0;
    return false;
}


/**
 * Function: generate_valid_grid
 * -----------------------------
 * Generate a random, completely filled, valid Sudoku grid.
 *
 * Parameters:
 * - sudoku: Pointer to the Sudoku structure to be overwritten.
 */
void generate_valid_grid(Sudoku *sudoku) {
    memset(sudoku->table, 0, sizeof(sudoku->table));
    fill_grid(sudoku);
}


// ---------------------------------------------------------------------------------------------------- //
// --- DIGGING SEQUENCES AND BOUNDS --- //


/**
 * Function: sample_cells_bound
 * ----------------------------
 * Generates the bound for the number of filled cells to leave in a Sudoku puzzle, based on the desired difficulty level.
 * Adjusts the range of filled cells to reflect different levels of difficulty.
 *
 * Parameters:
 * - level: Desired difficulty level (1-4).
 *
 * Returns:
 * - A random value for the number of cells to be filled:
 *   Level 1: 33-39 cells.
 *   Level 2: 28-32 cells.
 *   Level 3: 24-27 cells.
 *   Level 4: 19-23 cells.
 */
int sample_cells_bound(int level) {
    int bound = rand();
    if(level == 1) {
        return bound % 7 + 33;
    } else if(level == 2) {
        return bound % 5 + 28;
    } else if(level == 3) {
        return bound % 4 + 24;
    } else if(level == 4) {
        return bound % 5 + 19;
    }
    return 30;
}


// ---------------------------------------------------------------------------------------------------- //
// --- LEVEL FROM TECHNIQUES --- //


/**
 * Function: level_from_stats
 * --------------------------
 * Map the techniques used by the human solver to a difficulty level:
 * 1 = singles only, 2 = pairs, 3 = triples, 4 = X-Wing.
 *
 * Parameters:
 * - stats: Techniques counted by the human solver.
 *
 * Returns:
 * - The difficulty level (1-4).
 */
static int level_from_stats(SolverStats *stats) {
    if(stats->x_wing > 0) return 4;
    if(stats->naked_triple + stats->pointing_triple + stats->hidden_triple > 0) return 3;
    if(stats->naked_pair + stats->hidden_pair + stats->pointing_pair > 0) return 2;
    return 1;
}


// ---------------------------------------------------------------------------------------------------- //
// --- DIGGING --- //


/**
 * Function: dynamic_dig
 * ---------------------
 * Remove cells from a full grid, visiting every cell once in a random order.
 * A removal is kept only if the puzzle still has a unique solution and the
 * human solver can still solve it without techniques above the requested level.
 * Digging stops once only `cell_bound` givens are left.
 *
 * Parameters:
 * - sudoku: Pointer to the Sudoku grid to be modified.
 * - level: Desired difficulty level (1-4).
 * - cell_bound: Minimum number of cells that must remain filled in the puzzle.
 * - output_path: Folder passed to the human solver.
 */
void dynamic_dig(
    Sudoku *sudoku,
    int level,
    int cell_bound,
    char *output_path
) {
    int order[N * N];
    for(int i = 0; i < N * N; i++) order[i] = i;
    for(int i = N * N - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int tmp = order[i];
        order[i] = order[j];
        order[j] = tmp;
    }

    int total_givens = 0;
    for(int i = 0; i < N * N; i++) {
        if(sudoku->table[i / N][i % N] != 0) total_givens++;
    }

    for(int i = 0; i < N * N && total_givens > cell_bound; i++) {
        int row = order[i] / N;
        int col = order[i] % N;
        if(sudoku->table[row][col] == 0) continue;

        int backup = sudoku->table[row][col];
        sudoku->table[row][col] = 0;

        SolverStats temp_stats = {0};
        Sudoku temp_sudoku = *sudoku;
        bool solvable = solve_human(&temp_sudoku, &temp_stats, false, output_path);
        if(!solvable || level_from_stats(&temp_stats) > level || count_solutions(sudoku, 2) != 1) {
            // Restore if unsolvable by the human solver, too hard, or not unique
            sudoku->table[row][col] = backup;
            continue;
        }
        total_givens--;
    }
}


// ---------------------------------------------------------------------------------------------------- //
// --- LEVEL ASSESSMENT --- //

/**
 * Function: assess_level
 * ----------------------
 * Determines the difficulty level of a Sudoku puzzle based on the techniques required to solve it using a human-like solver.
 * Flags techniques into four categories and returns the level matching the puzzle's requirements.

 * Parameters:
 * - sudoku: Pointer to the Sudoku grid to be assessed.
 * - stats: Pointer to a `SolverStats` structure that tracks the solving techniques used.
 * - input_level: The desired difficulty level (1–4).

 * Returns:
 * - The assessed difficulty level if it matches `input_level`.
 * - -1 if the puzzle is unsolvable, doesn't match the desired level, or lacks the required techniques.
 */
int assess_level(
    Sudoku *sudoku,
    SolverStats *stats,
    int input_level,
    char *output_path
) {
    
    // Use the human solver and track the techniques used
    Sudoku sudoku_copy;
    memcpy(&sudoku_copy, sudoku, sizeof(Sudoku));
    bool solving_mode = true;
    if(!solve_human(&sudoku_copy, stats, solving_mode, output_path)) {
        return -1;
    }

    int assessed_level = level_from_stats(stats);

    // Check if the assessed level matches the input level
    if(assessed_level != input_level) {
        return -1;
    }
    return assessed_level;
}


// ---------------------------------------------------------------------------------------------------- //
// --- MAIN FUNCTION --- //


const char *level_3_seeds[] = {
    "Level3" PATH_SEPARATOR "puzzle1.txt",
    "Level3" PATH_SEPARATOR "puzzle2.txt",
    "Level3" PATH_SEPARATOR "puzzle3.txt",
    "Level3" PATH_SEPARATOR "puzzle4.txt",
    "Level3" PATH_SEPARATOR "puzzle5.txt",
    "Level3" PATH_SEPARATOR "puzzle6.txt",
    "Level3" PATH_SEPARATOR "puzzle7.txt",
    "Level3" PATH_SEPARATOR "puzzle8.txt",
    "Level3" PATH_SEPARATOR "puzzle9.txt",
    "Level3" PATH_SEPARATOR "puzzle10.txt"
};

const char *level_4_seeds[] = {
    "Level4" PATH_SEPARATOR "puzzle1.txt",
    "Level4" PATH_SEPARATOR "puzzle2.txt",
    "Level4" PATH_SEPARATOR "puzzle3.txt",
    "Level4" PATH_SEPARATOR "puzzle4.txt"
};


/**
 * Function: main
 * --------------
 * Entry point for the Sudoku generator program. Handles puzzle generation for difficulty levels 1–4.
 * Levels 1–2 are generated dynamically using a structured digging process, while levels 3–4 are based on pre-existing seed puzzles with random transformations.

 * Key Steps:
 * 1. Accepts user input for the desired difficulty level.
 * 2. For levels 1-2, generates a random full grid and removes cells while keeping the solution unique.
 * 3. For levels 3–4, selects a random pre-generated seed puzzle, applies random transformations, and ensures it adheres to the desired level.
 *    This is because generating hard puzzles on the fly could be computationally intensive, making the user experience slow.
 * 4. Writes the puzzle to a file once the human solver confirms it needs exactly the input level.

 * Returns:
 * - 0 on successful execution, 1 for invalid inputs or if no puzzle was found within MAX_ATTEMPTS.
 */
int main(
    int argc,
    char *argv[]
) {
    if(argc != 4) {
        printf("Usage: %s <level> <seeds_path> <output_path>\n", argv[0]);
        return 1;
    }
    srand(time(NULL));
    Sudoku sudoku;
    memset(sudoku.table, 0, sizeof(sudoku.table));

    // Grab and validate the input level
    int level = atoi(argv[1]);
    if(level < 1 || level > 4) {
        printf("Invalid level! Please enter a value between 1 and 4.\n");
        return 1;
    }

    bool found = false;
    for(int attempt = 0; attempt < MAX_ATTEMPTS && !found; attempt++) {
        if(level <= 2) {
            // Step 1: Generate a random full grid
            generate_valid_grid(&sudoku);

            // Step 2: Dig, keeping the puzzle unique and within the requested level
            int cell_bound = sample_cells_bound(level);
            dynamic_dig(&sudoku, level, cell_bound, argv[3]);

            // Step 3: Retry if too many givens are left
            int total_givens = 0;
            for(int i = 0; i < N; i++) {
                for(int j = 0; j < N; j++) {
                    if(sudoku.table[i][j] != 0) {
                        total_givens++;
                    }
                }
            }
            if(total_givens > cell_bound) {
                continue;
            }
        } else {
            // Step 1: Select a random seed puzzle for levels 3 and 4
            const char** seed_files = (level == 3) ? level_3_seeds : level_4_seeds;
            int seed_count = (level == 3) ? sizeof(level_3_seeds) / sizeof(level_3_seeds[0]) : sizeof(level_4_seeds) / sizeof(level_4_seeds[0]);
            int random_index = rand() % seed_count;
            char file_path[512];
            snprintf(file_path, sizeof(file_path), "%s" PATH_SEPARATOR "%s", argv[2], seed_files[random_index]);
            parse_file(&sudoku, file_path);

            // Step 2: Apply random transformations
            random_transformations(&sudoku);
        }

        // Keep the puzzle only if the human solver needs exactly the requested level
        SolverStats stats = {0};
        found = assess_level(&sudoku, &stats, level, argv[3]) == level;
    }

    if(!found) {
        printf("Could not generate a puzzle of level %d.\n", level);
        return 1;
    }

    char output_file[512];
    snprintf(output_file, sizeof(output_file), "%s" PATH_SEPARATOR "sudoku-gen.txt", argv[3]);
    write_to_file(&sudoku, output_file);
    return 0;
}
