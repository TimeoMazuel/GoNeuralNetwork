#ifndef GO_GAME_INTERFACE_H
#define GO_GAME_INTERFACE_H

#include <vector>

enum class Stone {
    EMPTY = 0,
    BLACK = 1,
    WHITE = 2 
};

struct Move {
    int row = -1;
    int col = -1;
    bool isPass = false;
};

class GoGameInterface {
public:
    /**
     * @brief resets the board
     */
    virtual void reset() = 0;

    virtual int getBoardSize() const = 0;

    virtual Stone getCurrentPlayer() const = 0;

    virtual Stone getStone(int row, int col) const = 0;

    virtual bool isLegalMove(const Move& move) const = 0;

    virtual std::vector<Move> getLegalMoves() const = 0;

    virtual bool playMove(const Move& move) = 0;

    virtual bool isGameOver() const = 0;

    virtual double getScore(Stone player) const = 0;

    virtual std::vector<int> getBoardState() const = 0;

    virtual ~GoGameInterface() = default;

    };

#endif