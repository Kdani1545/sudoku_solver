#ifndef HF01_SODOKU_SOLVER_SODOKU_HPP
#define HF01_SODOKU_SOLVER_SODOKU_HPP

#include "Board.hpp"
#include <vector>
#include <cstddef>

class Sudoku {
private:
    Board board_;

public:
    // A Sudoku egy Board-dal épül fel
    explicit Sudoku(const Board& board) : board_(board) {}

    // Ez indítja a megoldót (rekurzív backtracking)
    void solveSudoku() {
        (void)solveRec();
    }

    // Visszaadja a kész (vagy éppen aktuális) táblát
    [[nodiscard]] SudokuBoard getBoard() {
        SudokuBoard out;
        const size_t n = boardSize();
        out.resize(n, std::vector<int>(n, 0));
        for (size_t i = 0; i < n; ++i) {
            // Ha szeretnéd, közvetlenül is olvashatnád: out[i][j] = board_[i, j];
            // Itt biztosra megyünk: a getrow() a  Board API része.
            const auto row = board_.getrow(i);
            for (size_t j = 0; j < n; ++j) {
                out[i][j] = row[j];
            }
        }
        return out;
    }

private:
    // Táblaméret lekérdezése
    size_t boardSize() {
        return board_.getrow(0).size();
    }

    // Megkeresi a következő üres (0) cellát balról jobbra, fentről lefelé.
    // true: talált; false: nincs több üres -> kész a sudoku
    bool findEmpty(size_t& r, size_t& c)  {
        const size_t n = boardSize();
        for (size_t i = 0; i < n; ++i) {
            const auto row = board_.getrow(i);
            for (size_t j = 0; j < n; ++j) {
                if (row[j] == 0) { r = i; c = j; return true; }
            }
        }
        return false;
    }

    // A rekurzív backtracking motor:
    // - ha nincs üres cella: true (kész)
    // - különben a (r,c) helyre 1..n értékeket próbál:
    //   - ha board_(r,c,val) igaz (szabályos), akkor beír, rekurzió,
    //   - ha zsákutca, visszavon (0) és próbálja a következő értéket.
    bool solveRec() {
        size_t r, c;
        if (!findEmpty(r, c)) {
            return true; // nincs több üres cella -> megoldva
        }

        const size_t n = boardSize();
        for (int val = 1; val <= static_cast<int>(n); ++val) {
            if (board_(r, c, val)) {        // szabályos elhelyezés
                board_[r, c] = val;         // beírás
                if (solveRec()) return true; // ha innen megoldható, kész
                board_[r, c] = 0;           // visszavonás (backtrack)
            }
        }
        return false; // itt zsákutca: visszajelzés a hívónak
    }
};

#endif //HF01_SODOKU_SOLVER_SODOKU_HPP
