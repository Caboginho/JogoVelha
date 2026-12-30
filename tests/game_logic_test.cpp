#include "../include/Game.h"

#include <cstdlib>
#include <initializer_list>
#include <iostream>

namespace {
int failures = 0;
int soundCount = 0;

void expect(bool condition, const char* description) {
    if (!condition) {
        std::cerr << "FAIL: " << description << '\n';
        ++failures;
    }
}

void clearBoard() {
    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 3; ++col) board[row][col] = 0;
    }
    gameOver = false;
    winner = 0;
    winLine[0][0] = winLine[0][1] = -1;
    winLine[1][0] = winLine[1][1] = -1;
    winLineStep = 0;
}
}

// UI and audio side effects are replaced with no-op test doubles.
void playSound(const char*) { ++soundCount; }

int main() {
    expect(winLine[0][0] == -1 && winLine[0][1] == -1 &&
               winLine[1][0] == -1 && winLine[1][1] == -1,
           "a new process starts with no winning line");

    resetGame();
    expect(currentPlayer == 1 && !gameOver && winner == 0,
           "reset starts a new game with X");
    expect(soundCount == 1, "reset plays the start sound");
    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 3; ++col) {
            expect(board[row][col] == 0 && animationStep[row][col] == 0,
                   "reset clears board and mark animation");
        }
    }

    for (int player : {1, 2}) {
        for (int index = 0; index < 3; ++index) {
            clearBoard();
            for (int col = 0; col < 3; ++col) board[index][col] = player;
            checkWinner();
            expect(gameOver && winner == player,
                   "each horizontal line is awarded to its player");
            expect(winLine[0][0] == index && winLine[0][1] == 0 &&
                       winLine[1][0] == index && winLine[1][1] == 2,
                   "horizontal win line points to the winning row");

            clearBoard();
            for (int row = 0; row < 3; ++row) board[row][index] = player;
            checkWinner();
            expect(gameOver && winner == player,
                   "each vertical line is awarded to its player");
            expect(winLine[0][0] == 0 && winLine[0][1] == index &&
                       winLine[1][0] == 2 && winLine[1][1] == index,
                   "vertical win line points to the winning column");
        }

        clearBoard();
        for (int i = 0; i < 3; ++i) board[i][i] = player;
        checkWinner();
        expect(gameOver && winner == player && winLine[0][0] == 0 &&
                   winLine[1][1] == 2,
               "top-left diagonal win is detected");

        clearBoard();
        for (int i = 0; i < 3; ++i) board[i][2 - i] = player;
        checkWinner();
        expect(gameOver && winner == player && winLine[0][1] == 2 &&
                   winLine[1][0] == 2 && winLine[1][1] == 0,
               "top-right diagonal win is detected");
    }

    clearBoard();
    const int draw[3][3] = {{1, 2, 1}, {1, 2, 2}, {2, 1, 1}};
    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 3; ++col) board[row][col] = draw[row][col];
    }
    checkWinner();
    expect(gameOver && winner == 3, "a full board without a line is a draw");
    expect(winLine[0][0] == -1 && winLine[0][1] == -1 &&
               winLine[1][0] == -1 && winLine[1][1] == -1,
           "a draw does not create a winning line");

    clearBoard();
    board[0][0] = 1;
    board[1][1] = 2;
    board[2][2] = 1;
    checkWinner();
    expect(!gameOver && winner == 0,
           "a partial diagonal does not finish the game");

    if (failures != 0) {
        std::cerr << failures << " game logic check(s) failed.\n";
        return EXIT_FAILURE;
    }
    std::cout << "All game logic checks passed.\n";
    return EXIT_SUCCESS;
}
