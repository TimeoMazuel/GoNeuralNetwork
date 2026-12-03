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

    if (isGameOver()) {return moves;}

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
    if (!isLegalMove(move)) {return false;}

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
        if (board[index] == player) {++score;}

        if (board[index] != Stone::EMPTY || visited[index]) {continue;}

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

std::string GoGame::encodeBoard() const {
    std::string key;
    key.reserve(board.size());

    for (Stone stone : board) {
        if (stone == Stone::BLACK) {
            key.push_back('1');
        } else if (stone == Stone::WHITE) {
            key.push_back('2');
        } else {
            key.push_back('0');
        }
    }

    return key;
}

void GoGame::reset() {
    board.assign(boardSize * boardSize, Stone::EMPTY);
    currentPlayer = Stone::BLACK;
    consecutivePasses = 0;
    boardHistory.clear();
    boardHistory.insert(encodeBoard());
}

int GoGame::getBoardSize() const {
    return boardSize;
}

Stone GoGame::getCurrentPlayer() const {return currentPlayer;}

Stone GoGame::getStone(int row, int col) const {
    if (row < 0 || row >= boardSize || col < 0 || col >= boardSize) {
        throw std::out_of_range("Position is outside the board");
    }

    return board[row * boardSize + col];
}

bool GoGame::isGameOver() const {
    return consecutivePasses >= 2;
}

std::vector<int> GoGame::getBoardState() const {
    std::vector<int> state;
    state.reserve(board.size());

    for (Stone stone : board) {
        if (stone == Stone::BLACK) {
            state.push_back(1);
        } else if (stone == Stone::WHITE) {
            state.push_back(2);
        } else {
            state.push_back(0);
        }
    }

    return state;
}

bool GoGame::isLegalMove(const Move& move) const {
    if (isGameOver()) {
        return false;
    }
    if (move.isPass) {
        return true;
    }

    if (move.row < 0 || move.row >= boardSize ||
        move.col < 0 || move.col >= boardSize) {
        return false;
    }

    int index = move.row * boardSize + move.col;
    if (board[index] != Stone::EMPTY) {
        return false;
    }

    GoGame trial = *this;
    trial.placeAndCapture(index);

    if (trial.countLiberties(trial.findGroup(index)) == 0) {
        return false;
    }

    return !boardHistory.contains(trial.encodeBoard());
}

void GoGame::placeAndCapture(int index) {
    board[index] = currentPlayer;

    Stone opponent = (currentPlayer == Stone::BLACK)
                     ? Stone::WHITE
                     : Stone::BLACK;

    for (int neighbor : getNeighbors(index)) {
        if (board[neighbor] == opponent) {
            std::vector<int> group = findGroup(neighbor);

            if (countLiberties(group) == 0) {
                removeGroup(group);
            }
        }
    }
}

int GoGame::countLiberties(const std::vector<int>& group) const {
    std::vector<bool> counted(board.size(), false);
    int liberties = 0;

    for (int stoneIndex : group) {
        for (int neighbor : getNeighbors(stoneIndex)) {
            if (board[neighbor] == Stone::EMPTY && !counted[neighbor]) {
                counted[neighbor] = true;
                ++liberties;
            }
        }
    }

    return liberties;
}

void GoGame::removeGroup(const std::vector<int>& group) {
    for (int stoneIndex : group) {
        board[stoneIndex] = Stone::EMPTY;
    }
}