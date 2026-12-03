#ifndef GO_GAME_H
#define GO_GAME_H

#include "GoGameInterface.h"
#include <stdexcept>
#include <string>
#include <unordered_set>
#include <vector>

class GoGame : public GoGameInterface {
private:
    int boardSize;
    double komi;
    std::vector<Stone> board;
    Stone currentPlayer;
    int consecutivePasses = 0;
    std::unordered_set<std::string> boardHistory;

    std::vector<int> getNeighbors(int index) const;
    std::vector<int> findGroup(int start) const;
    int countLiberties(const std::vector<int>& group) const;
    void removeGroup(const std::vector<int>& group);
    void placeAndCapture(int index);
    std::string encodeBoard() const;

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
    /**
     * @brief Plays a move for the current player.
     * @param move The move to play.
     * @return True if the move was played successfully, false otherwise.
     */
    bool playMove(const Move& move) override;
    /**
     * @brief Checks if the game is over (both players passed consecutively).
     * @return True if the game is over, false otherwise.
     */
    bool isGameOver() const override;
    /**
     * @brief Calculates the score for the specified player.
     * @param player Stone::BLACK or Stone::WHITE.
     * @return The score for the player.
     */
    double getScore(Stone player) const override;
    /**
     * @brief Returns the current board state as a vector of integers.
     * @return Vector representing the board state (0 for EMPTY, 1 for BLACK, 2 for WHITE).
     */
    std::vector<int> getBoardState() const override;
    /**
     * @brief Returns whether a pass move would end the game.
     * @return True if ends the game, false otherwise.
     */
    bool passEndsGame() const;

};

#endif