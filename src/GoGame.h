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
    /**
     * @param size Number of intersections along one side of the board.
     * @param komiPoints Bonus added to White's score.
     * @brief Creates an empty square board with Black to play.
     */
    explicit GoGame(int size, double komiPoints = 2.5);

    void reset() override;
    int getBoardSize() const override;
    /**
     * @brief Returns the current player to play.
     * @return Stone::BLACK or Stone::WHITE.
     */
    Stone getCurrentPlayer() const override;
    /**
     * @brief Returns the stone at the specified position.
     * @param row Row index (0-based).
     * @param col Column index (0-based).
     * @return Stone::BLACK, Stone::WHITE, or Stone::EMPTY.
     */
    Stone getStone(int row, int col) const override;
    /**
     * @brief Checks if a move is legal.
     * @param move The move to check.
     * @return True if the move is legal, false otherwise.
     */
    bool isLegalMove(const Move& move) const override;
    /**
     * @brief Returns a list of all legal moves for the current player.
     * @return Vector of legal moves.
     */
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