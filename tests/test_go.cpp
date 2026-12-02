#include "GoGame.h"
#include <gtest/gtest.h>
#include <vector>

TEST(GoGameTest, OpeningBoardAndFirstMove) {
    GoGame game(5);

    EXPECT_EQ(game.getCurrentPlayer(), Stone::BLACK);
    EXPECT_EQ(game.getLegalMoves().size(), 26u);

    EXPECT_TRUE(game.playMove(Move{0, 0, false}));
    EXPECT_EQ(game.getStone(0, 0), Stone::BLACK);
    EXPECT_EQ(game.getCurrentPlayer(), Stone::WHITE);
}

TEST(GoGameTest, CornerCapture) {
    GoGame game(5);

    EXPECT_TRUE(game.playMove(Move{0, 1, false}));
    EXPECT_TRUE(game.playMove(Move{0, 0, false}));
    EXPECT_EQ(game.getStone(0, 0), Stone::WHITE);

    EXPECT_TRUE(game.playMove(Move{1, 0, false}));
    EXPECT_EQ(game.getStone(0, 0), Stone::EMPTY);
}

TEST(GoGameTest, TwoPassesAndReset) {
    GoGame game(5);
    Move pass{-1, -1, true};

    EXPECT_TRUE(game.playMove(pass));
    EXPECT_FALSE(game.isGameOver());

    EXPECT_TRUE(game.playMove(pass));
    EXPECT_TRUE(game.isGameOver());
    EXPECT_TRUE(game.getLegalMoves().empty());

    game.reset();
    EXPECT_FALSE(game.isGameOver());
    EXPECT_EQ(game.getCurrentPlayer(), Stone::BLACK);
    EXPECT_EQ(game.getLegalMoves().size(), 26u);
}

TEST(GoGameTest, SuicideMoveRejected) {
    GoGame game(5);

    EXPECT_TRUE(game.playMove(Move{0, 1, false}));
    EXPECT_TRUE(game.playMove(Move{0, 0, false}));
    EXPECT_TRUE(game.playMove(Move{1, 0, false}));

    Move corner{0, 0, false};
    auto boardBefore = game.getBoardState();

    EXPECT_FALSE(game.isLegalMove(corner));
    EXPECT_FALSE(game.playMove(corner));
    EXPECT_EQ(game.getBoardState(), boardBefore);
    EXPECT_EQ(game.getCurrentPlayer(), Stone::WHITE);
}

TEST(GoGameTest, NeutralTerritoryAndKomi) {
    GoGame game(3, 2.5);

    EXPECT_TRUE(game.playMove(Move{0, 0, false}));
    EXPECT_TRUE(game.playMove(Move{2, 2, false}));

    EXPECT_DOUBLE_EQ(game.getScore(Stone::BLACK), 1.0);
    EXPECT_DOUBLE_EQ(game.getScore(Stone::WHITE), 3.5);
}

TEST(GoGameTest, KoBlocksImmediateRecapture) {
    GoGame game(5);
    std::vector<Move> setup = {
        {0, 1, false}, {1, 1, false},
        {1, 0, false}, {0, 2, false},
        {2, 1, false}, {2, 2, false},
        {4, 4, false}, {1, 3, false}
    };

    for (const Move& move : setup) {
        EXPECT_TRUE(game.playMove(move));
    }

    EXPECT_TRUE(game.playMove(Move{1, 2, false}));
    EXPECT_EQ(game.getStone(1, 1), Stone::EMPTY);

    Move recapture{1, 1, false};
    auto boardAfterCapture = game.getBoardState();

    EXPECT_FALSE(game.isLegalMove(recapture));
    EXPECT_FALSE(game.playMove(recapture));
    EXPECT_EQ(game.getBoardState(), boardAfterCapture);
    EXPECT_EQ(game.getCurrentPlayer(), Stone::WHITE);
}

TEST(GoGameTest, ConnectedGroupCaptured) {
    GoGame game(5);

    EXPECT_TRUE(game.playMove(Move{1, 0, false}));
    EXPECT_TRUE(game.playMove(Move{0, 0, false}));
    EXPECT_TRUE(game.playMove(Move{1, 1, false}));
    EXPECT_TRUE(game.playMove(Move{0, 1, false}));

    EXPECT_EQ(game.getStone(0, 0), Stone::WHITE);
    EXPECT_EQ(game.getStone(0, 1), Stone::WHITE);

    EXPECT_TRUE(game.playMove(Move{0, 2, false}));
    EXPECT_EQ(game.getStone(0, 0), Stone::EMPTY);
    EXPECT_EQ(game.getStone(0, 1), Stone::EMPTY);
}

TEST(GoGameTest, ResetClearsBoardAndHistory) {
    GoGame game(5);
    Move opening{1, 0, false};

    EXPECT_TRUE(game.playMove(opening));
    game.reset();

    EXPECT_EQ(game.getCurrentPlayer(), Stone::BLACK);
    EXPECT_FALSE(game.isGameOver());
    EXPECT_EQ(game.getBoardState(), std::vector<int>(25, 0));
    EXPECT_TRUE(game.playMove(opening));
}

TEST(GoGameTest, BlackTerritoryCounted) {
    GoGame game(3, 0.0);

    EXPECT_TRUE(game.playMove(Move{0, 1, false}));
    EXPECT_TRUE(game.playMove(Move{2, 2, false}));
    EXPECT_TRUE(game.playMove(Move{1, 0, false}));

    EXPECT_EQ(game.getStone(0, 0), Stone::EMPTY);
    EXPECT_DOUBLE_EQ(game.getScore(Stone::BLACK), 3.0);
    EXPECT_DOUBLE_EQ(game.getScore(Stone::WHITE), 1.0);
}