#ifndef GO_GAME_H
#define GO_GAME_H

#include "GoGameInterface.h"

#include <stdexcept>
#include <string>
#include <unordered_set>
#include <vector>
#endif

class GoGame : public GoGameInterface {
private:
    int boardSize;
    double komi;
    std::vector<Stone> board;
    Stone currentPlayer;
    int consecutivePasses = 0;
    std::unordered_set<std::string> boardHistory;

    std::vector<int> getNeighbors(int index) const {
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

    std::vector<int> findGroup(int start) const {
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

    int countLiberties(const std::vector<int>& group) const {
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

    void removeGroup(const std::vector<int>& group) {
        for (int stoneIndex : group) {
            board[stoneIndex] = Stone::EMPTY;
        }
    }

    std::string encodeBoard() const {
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

    void placeAndCapture(int index) {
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

public:
    bool passEndsGame() const {return consecutivePasses == 1;}

    explicit GoGame(int size, double komiPoints = 2.5)
        : boardSize(size), komi(komiPoints), currentPlayer(Stone::BLACK) {
        reset();
    }

    int getBoardSize() const override {
        return boardSize;
    }

    Stone getCurrentPlayer() const override {
        return currentPlayer;
    }

    Stone getStone(int row, int col) const override {
        if (row < 0 || row >= boardSize || col < 0 || col >= boardSize) {
            throw std::out_of_range("Position is outside the board");
        }

        return board[row * boardSize + col];
    }

    void reset() override {
        board.assign(boardSize * boardSize, Stone::EMPTY);
        currentPlayer = Stone::BLACK;
        consecutivePasses = 0;
        boardHistory.clear();
        boardHistory.insert(encodeBoard());
    }

    bool isGameOver() const override {
        return consecutivePasses >= 2;
    }

    std::vector<int> getBoardState() const override {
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

    std::vector<Move> getLegalMoves() const override;
    bool playMove(const Move& move) override;
    double getScore(Stone player) const override;

    bool isLegalMove(const Move& move) const override {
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
};

 