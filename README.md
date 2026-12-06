## Sudoku solver & generator

### 20875 - SWE Project

- Tommaso Vezzoli
- Giulio Pirotta

---

### Description

A Streamlit web application that solves Sudoku puzzles, explains how to solve them step by step, and
generates new puzzles at four difficulty levels. The solving and generation logic is written in C and
called by the Python front end as two small executables.

**Solver** (`run_solver.exe`)
- Exact solver: backtracking that always branches on the empty cell with the fewest candidates. It
  returns up to five solutions, so puzzles with several solutions are handled too, and it rejects grids
  that break the Sudoku rules or have no solution.
- Human-style solver: keeps a candidate bitmask for every cell and applies, from simplest to hardest,
  naked and hidden singles, pointing pairs and triples (box/line reduction), naked and hidden pairs,
  naked and hidden triples, and X-Wing. Each deduction is logged and shown in the app as a hint.

**Generator** (`run_generator.exe`)
- Levels 1 and 2: fills a random complete grid, then removes cells in a random order, keeping a removal
  only if the puzzle still has a unique solution and stays solvable with the techniques of that level.
- Levels 3 and 4: starts from a small set of hard seed puzzles (`src/Seeds/`) and applies random
  symmetries (digit relabelling, band swaps, rotations, reflections).
- Every puzzle is graded by the human-style solver and kept only if it needs exactly the requested level:
  1 = singles, 2 = pairs, 3 = triples, 4 = X-Wing.

---

### Folder structure

```
Sudoku/
├── .streamlit/config.toml
├── custom_component/       # editable Sudoku grid (Streamlit custom component)
├── src/
│   ├── generator.c         # puzzle generator (main)
│   ├── solver_backtrack.c  # exact solver (main)
│   ├── solver_human.c/.h   # human-style techniques, used for hints and grading
│   ├── helpers.c/.h        # validity checks and candidate computation
│   ├── io.c/.h             # file parsing and writing
│   ├── Seeds/              # seed puzzles for levels 3 and 4
│   ├── Solutions/          # solver output (runtime)
│   └── Tmp/                # temporary files (runtime)
├── gui_streamlit.py        # Streamlit app
├── gui_utils.py            # app helpers
├── run_solver.exe          # Windows build of the solver
├── run_generator.exe       # Windows build of the generator
├── sample.txt              # example input file
├── makefile
├── packages.txt            # system packages for hosting on Linux (wine64)
└── requirements.txt
```

---

### Usage

#### 1. Install the required packages
```
pip install -r requirements.txt
```

#### 2. Compile the C files
The repository ships Windows executables. To rebuild them, or to build native ones:
```
make            # native build with gcc (Linux, WSL, or MinGW on Windows)
make windows    # cross-compile the Windows executables from Linux with MinGW-w64
```
On Linux and macOS the app runs a native build directly; if it finds the Windows executables instead,
it runs them through `wine64`.

#### 3. Run the application
```
streamlit run gui_streamlit.py
```

Puzzles can be typed into the grid or uploaded as a text file of nine lines with nine space-separated
digits each, using 0 for an empty cell (see `sample.txt`).

---

### Next steps
- [ ] Solve and generate non 9x9 Sudoku puzzles
- [ ] Add more advanced techniques to the human-style solver (e.g. Swordfish, XY-Wing)
- [ ] Generate level 3 and 4 puzzles from scratch instead of using seeds
- [ ] Publish the application online
