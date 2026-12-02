#include "GoGame.h"

std::vector<int> GoGame::getNeighbors(int index) const {
    std::vector<int> neighbors;
    int row = index / boardSize;
    int col = index % boardSize;

    if (row > 0) {
        neighbors.push_back(index - boardSize);
    }
    if (row < boardSize - 1) {
        neighbors.push_back(index + boardSize);
    }
    if (col > 0) {
        neighbors.push_back(index - 1);
    }
    if (col < boardSize - 1) {
        neighbors.push_back(index + 1);
    }

    return neighbors;
}


std::vector<Move> GoGame::getLegalMoves() const {
    std::vector<Move> moves;

    if (isGameOver()) {
        return moves;
    }

    for (int row = 0; row < boardSize; ++row) {
        for (int col = 0; col < boardSize; ++col) {
            Move candidate{row, col, false};

            if (isLegalMove(candidate)) {
                moves.push_back(candidate);
            }
        }
    }

    moves.push_back(Move{-1, -1, true});
    return moves;
}

std::vector<int> GoGame::findGroup(int start) const {
    std::vector<int> group;
    Stone color = board[start];

    if (color == Stone::EMPTY) {
        return group;
    }

    std::vector<bool> visited(board.size(), false);
    group.push_back(start);
    visited[start] = true;

    for (std::size_t i = 0; i < group.size(); ++i) {
        int current = group[i];

        for (int neighbor : getNeighbors(current)) {
            if (!visited[neighbor] && board[neighbor] == color) {
                visited[neighbor] = true;
                group.push_back(neighbor);
            }
        }
    }

    return group;
}

bool GoGame::playMove(const Move& move) {
    if (!isLegalMove(move)) {
        return false;
    }

    if (move.isPass) {
        ++consecutivePasses;
    } else {
        int index = move.row * boardSize + move.col;
        placeAndCapture(index);
        boardHistory.insert(encodeBoard());
        consecutivePasses = 0;
    }

    currentPlayer = (currentPlayer == Stone::BLACK)
                    ? Stone::WHITE
                    : Stone::BLACK;

    return true;
}

bool GoGame::passEndsGame() const {
    return consecutivePasses >= 1;
}

double GoGame::getScore(Stone player) const {
    if (player == Stone::EMPTY) {
        throw std::invalid_argument("Choose BLACK or WHITE to get a score");
    }

    double score = (player == Stone::WHITE) ? komi : 0.0;
    std::vector<bool> visited(board.size(), false);

    for (int index = 0; index < boardSize * boardSize; ++index) {
        if (board[index] == player) {
            ++score;
        }

        if (board[index] != Stone::EMPTY || visited[index]) {
            continue;
        }

        std::vector<int> region{index};
        visited[index] = true;
        bool touchesBlack = false;
        bool touchesWhite = false;

        for (std::size_t i = 0; i < region.size(); ++i) {
            for (int neighbor : getNeighbors(region[i])) {
                Stone stone = board[neighbor];

                if (stone == Stone::BLACK) {
                    touchesBlack = true;
                } else if (stone == Stone::WHITE) {
                    touchesWhite = true;
                } else if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    region.push_back(neighbor);
                }
            }
        }

        bool blackTerritory = touchesBlack && !touchesWhite;
        bool whiteTerritory = touchesWhite && !touchesBlack;

        if ((player == Stone::BLACK && blackTerritory) ||
            (player == Stone::WHITE && whiteTerritory)) {
            score += region.size();
        }
    }

    return score;
}