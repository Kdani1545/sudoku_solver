#include "Sudoku.hpp"
#include "woodpecker.hpp"

extern inline bool operator==(const SudokuBoard &lhs, const SudokuBoard &rhs){
    if (lhs.size() != rhs.size()) return false;
    for (size_t i = 0; i < lhs.size(); i++) {
        if (lhs[i].size() != rhs[i].size()) return false;
        for (size_t j = 0; j < lhs[i].size(); j++) {
            if (lhs[i][j] != rhs[i][j]) {
                return false;
            }
        }
    }
    return true;
}

extern inline size_t countZeros(const SudokuBoard &board) {
    size_t count = 0;
    for (const auto &row : board) {
        for (const auto &elem : row) {
            if (elem == 0) {
                count++;
            }
        }
    }
    return count;
}

TEST("Small empty board", 1) {
    const SudokuBoard test = {{
        {{ 0, 0, 0, 0 }},
        {{ 0, 0, 0, 0 }},
        {{ 0, 0, 0, 0 }},
        {{ 0, 0, 0, 0 }},
    }};
    const Board testBoard(test);

    Sudoku sudoku(testBoard);
    sudoku.solveSudoku();
    const SudokuBoard solvedBoard = sudoku.getBoard();
    CHECK_EQ(solvedBoard.size(), test.size());
    CHECK_EQ(countZeros(solvedBoard), 0uz);
}

TEST("Small basic board", 1) {
    const SudokuBoard test = {{
        {{ 1, 3, 0, 2 }},
        {{ 0, 2, 1, 0 }},
        {{ 2, 4, 0, 1 }},
        {{ 0, 1, 2, 0 }},
    }};
    const Board testBoard(test);

    const SudokuBoard ref = {{
        {{ 1, 3, 4, 2 }},
        {{ 4, 2, 1, 3 }},
        {{ 2, 4, 3, 1 }},
        {{ 3, 1, 2, 4 }},
    }};

    Sudoku sudoku(testBoard);
    sudoku.solveSudoku();
    const SudokuBoard solvedBoard = sudoku.getBoard();
    CHECK_EQ(countZeros(solvedBoard), 0uz);
    CHECK_EQ(solvedBoard == ref, true);
}

TEST("Test with one missing element", 1) {
    const SudokuBoard ref = {{
        {{ 4, 6, 1, 3, 2, 9, 5, 8, 7 }},
        {{ 7, 5, 2, 1, 4, 8, 9, 6, 3 }},
        {{ 9, 8, 3, 6, 7, 5, 2, 1, 4 }},
        {{ 6, 1, 7, 2, 9, 4, 8, 3, 5 }},
        {{ 3, 2, 4, 5, 8, 1, 7, 9, 6 }},
        {{ 5, 9, 8, 7, 6, 3, 4, 2, 1 }},
        {{ 8, 3, 6, 4, 5, 2, 1, 7, 9 }},
        {{ 1, 4, 9, 8, 3, 7, 6, 5, 2 }},
        {{ 2, 7, 5, 9, 1, 6, 3, 4, 8 }}
    }};

    for (int i = 0; i < 81; i++) {
        Board changedBoard(ref);
        changedBoard[i/9, i%9] = 0;
        Sudoku sudoku(changedBoard);
        sudoku.solveSudoku();
        SudokuBoard solvedBoard = sudoku.getBoard();
        CHECK_EQ(countZeros(solvedBoard), 0uz);
        CHECK_EQ(solvedBoard == ref, true);
    }
}

TEST("Empty board", 1) {
    const SudokuBoard test = {{
        {{0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {{0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {{0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {{0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {{0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {{0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {{0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {{0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {{0, 0, 0, 0, 0, 0, 0, 0, 0}}
    }};
    Sudoku sudoku{Board(test)};
    sudoku.solveSudoku();
    const SudokuBoard solvedBoard = sudoku.getBoard();
    CHECK_EQ(solvedBoard.size(), test.size());
    CHECK_EQ(countZeros(solvedBoard), 0uz);
}

TEST("Hard Sudoku", 1) {
    const SudokuBoard test = {{
        {{0, 3, 0, 2, 0, 0, 1, 0, 0}},
        {{0, 4, 0, 0, 0, 5, 0, 8, 0}},
        {{0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {{0, 0, 3, 0, 7, 0, 0, 1, 0}},
        {{7, 0, 6, 0, 0, 0, 0, 0, 0}},
        {{0, 5, 0, 0, 0, 3, 0, 9, 0}},
        {{0, 0, 0, 0, 0, 7, 6, 0, 0}},
        {{4, 6, 0, 0, 5, 0, 2, 0, 0}},
        {{0, 1, 0, 0, 0, 8, 4, 0, 0}}
    }};
    const Board testBoard(test);

    const SudokuBoard ref = {{
        {{5, 3, 8, 2, 4, 9, 1, 6, 7}},
        {{6, 4, 2, 7, 1, 5, 9, 8, 3}},
        {{9, 7, 1, 3, 8, 6, 5, 2, 4}},
        {{2, 9, 3, 5, 7, 4, 8, 1, 6}},
        {{7, 8, 6, 1, 9, 2, 3, 4, 5}},
        {{1, 5, 4, 8, 6, 3, 7, 9, 2}},
        {{8, 2, 9, 4, 3, 7, 6, 5, 1}},
        {{4, 6, 7, 9, 5, 1, 2, 3, 8}},
        {{3, 1, 5, 6, 2, 8, 4, 7, 9}}
    }};

    Sudoku sudoku(testBoard);
    sudoku.solveSudoku();
    const SudokuBoard solvedBoard = sudoku.getBoard();
    CHECK_EQ(countZeros(solvedBoard), 0uz);
    CHECK_EQ(solvedBoard == ref, true);
}

WOODPECKER_MAIN(-1,-1);
