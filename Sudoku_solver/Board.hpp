#ifndef HF01_SODOKU_SOLVER_BOARD_HPP
#define HF01_SODOKU_SOLVER_BOARD_HPP

#include <stdexcept>
#include <vector>
#include <bits/ios_base.h>
#include <cmath>

#define SudokuBoard std::vector<std::vector<int>>

/**
 * Functions for comparing the boards in the tests. Implementation is in the main file.
 */
extern inline bool operator==(const SudokuBoard &lhs, const SudokuBoard &rhs);
extern inline size_t countZeros(const SudokuBoard &board);

class Board {
private:
    SudokuBoard sudokuBoard;
    size_t size;
public:
    /**
     * @param board A valid Sudoku board represented as a 2D vector.
     */
    explicit Board(SudokuBoard board){
        sudokuBoard = board;
        size  = board.size();

    }

    std::vector<int> getrow(int row){return sudokuBoard.at(row);}

    std::vector<int> getcolumn(int col) {
         std::vector<int> column;
        for (size_t i=0; i<size;i++) {
            column.push_back(sudokuBoard.at(i).at(col));
        }
        return column;
    }

    std::vector<int> getblock(int row, int col) {
        std::vector<int> block;
        int blocksize= static_cast<int> (floor(sqrt(size)));
        int startrow = (row/blocksize)*blocksize;
        int startcol = (col/blocksize)*blocksize;
        for (int i=startrow; i<startrow+blocksize; i++) {
            for (int j=startcol; j<startcol+blocksize; j++) {
                block.push_back(sudokuBoard.at(i).at(j));
            }
        }
        return block;
    }

    /**
     * Checks if the specified number can be placed at the given row and column.
     * @param row The row index.
     * @param col The column index.
     * @param n The number to check.
     * @return True if placing n at (row, col) is allowed, false otherwise.
     */
    bool operator()(size_t row, size_t col, int n) {
        return (checkrow(row, n)) && (checkcol(col, n)) && (checkblock(row, col, n));
    };
    bool checkrow (int row, int n) {
       std::vector<int> sor = getrow(row);
        for (size_t i=0; i<sor.size(); i++) {
            if (sor.at(i)==n) return false;
        }
        return true;
    }
    bool checkcol (int col, int n) {
        std::vector<int> oszlop = getcolumn(col);
        for (size_t i=0; i<oszlop.size(); i++) {
            if (oszlop.at(i)==n) return false;
        }
        return true;
    }
    bool checkblock (int row,int col, int n) {
        std::vector<int> block = getblock(row, col);
        for (size_t i=0; i<block.size(); i++) {
            if (block.at(i)==n) return false;
        }
        return true;
    }


    /**
     * Returns a reference to the element at the specified row and column.
     * @param row The row index.
     * @param col The column index.
     * @return Reference to the element at (row, col).
     */
    int& operator[](size_t row, size_t col) {
        if (row >= size || col >= size) {
            throw std::out_of_range("Index out of range");
        }
        return sudokuBoard[row][col];
    }
};

#endif //HF01_SODOKU_SOLVER_BOARD_HPP