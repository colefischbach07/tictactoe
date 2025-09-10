// tictactoe.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <vector>

const int SIZE = 3;

void printBoard(const std::vector<std::vector<char>>& board) {
    std::cout << "\n";
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            std::cout << " " << board[i][j];
            if (j < SIZE - 1) std::cout << " |";
        }
        std::cout << "\n";
        if (i < SIZE - 1) std::cout << "---+---+---\n";
    }
    std::cout << "\n";
}

bool checkWin(const std::vector<std::vector<char>>& board, char player) {
    // Check rows and columns
    for (int i = 0; i < SIZE; ++i) {
        if ((board[i][0] == player && board[i][1] == player && board[i][2] == player) ||
            (board[0][i] == player && board[1][i] == player && board[2][i] == player))
            return true;
    }
    // Check diagonals
    if ((board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
        (board[0][2] == player && board[1][1] == player && board[2][0] == player))
        return true;
    return false;
}

bool checkDraw(const std::vector<std::vector<char>>& board) {
    for (int i = 0; i < SIZE; ++i)
        for (int j = 0; j < SIZE; ++j)
            if (board[i][j] == ' ')
                return false;
    return true;
}

int main()
{
    std::vector<std::vector<char>> board(SIZE, std::vector<char>(SIZE, ' '));
    char currentPlayer = 'X';
    int row, col;

    std::cout << "Tic Tac Toe\n";
    printBoard(board);

    while (true) {
        std::cout << "Player " << currentPlayer << ", enter your move (row and column: 1-3 1-3): ";
        std::cin >> row >> col;
        if (std::cin.fail() || row < 1 || row > 3 || col < 1 || col > 3 || board[row - 1][col - 1] != ' ') {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid move. Try again.\n";
            continue;
        }
        board[row - 1][col - 1] = currentPlayer;
        printBoard(board);

        if (checkWin(board, currentPlayer)) {
            std::cout << "Player " << currentPlayer << " wins!\n";
            break;
        }
        if (checkDraw(board)) {
            std::cout << "It's a draw!\n";
            break;
        }
        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }
}