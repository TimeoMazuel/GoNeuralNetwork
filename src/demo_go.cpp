#include "GoGame.h"
#include <iostream>

void printBoard(const GoGame& game) {
    for (int row = 0; row < game.getBoardSize(); ++row) {
        for (int col = 0; col < game.getBoardSize(); ++col) {
            Stone stone = game.getStone(row, col);
            char symbol = '.';
            if (stone == Stone::BLACK) symbol = 'B';
            if (stone == Stone::WHITE) symbol = 'W';
            std::cout << symbol << ' ';
        }
        std::cout << '\n';
    }
}

int main() {
    GoGame game(5);
    game.playMove(Move{1, 0, false});
    game.playMove(Move{0, 0, false});
    game.playMove(Move{1, 1, false});
    game.playMove(Move{0, 1, false});

    std::cout << "Before capture:\n";
    printBoard(game);

    game.playMove(Move{0, 2, false});

    std::cout << "\nAfter Black plays (0, 2):\n";
    printBoard(game);
}