/**
 * @file GoTraining.cpp
 * 
 * @brief the implementation of the go training ADT
 */

#include "GoTraining.h"

GoTraining::GoTraining(const std::string& filename) : network(std::vector<int>{5,5}) {
    NeuralNetworkFactory factory;

    network = factory.getNetworkFromFile(filename);

    size = std::pow(network.getNodeDataAtLayer(1).weights[0].size() - 3, 0.5);
}

GoTraining::GoTraining(const int& boardSize, const std::vector<int> layerSizes) : size(boardSize), network(std::vector<int>{5,5}) {
    std::vector<int> layers {boardSize * boardSize + 3};

    for (int i : layerSizes) {layers.push_back(i);}

    layers.push_back(boardSize * boardSize + 1);

    network = NeuralNetwork(layers);
}

void GoTraining::Train(const int& amount, const int& saveInterval, const int& batchSize, const float& randomnessVariance, const std::string filename) {
    if (randomnessVariance <= 0) {
        throw std::out_of_range("randomnessVariance must be a positive number!");
    }
    if (batchSize <= 1) {
        throw std::out_of_range("batchSize must be 1 or greater!");
    }
    if (amount <= 1) {
        throw std::out_of_range("amount must be 1 or greater!");
    }

    for (int runs = 0; runs < amount; runs++) {

        std::vector<NeuralNetwork> networks {network};

        for (int i = 0; i < batchSize; i++) {
            networks.push_back(network.getRandomizedNetwork(randomnessVariance));
        }

        network = tournamentBracket(networks);
        if ((runs + 1) % saveInterval == 0) {
            network.saveNetworkToFile(filename);
            std::cout << "Current generation: " << runs << std::endl;
        }
    }
    network.saveNetworkToFile(filename);
}

void GoTraining::printMockGame() const {

    GoGame board(size);
    int runsCount = 0;

    while (!board.isGameOver()) {
        std::string player;
        std::string temp;

        std::string bar = "[";
        int barSize = 20;
        std::string blackColor = "\x1b[38;2;255;0;0m";
        std::string whiteColor = "\x1b[38;2;0;255;0m";
        float total = board.getScore(Stone::WHITE) + board.getScore(Stone::BLACK);
        float percentage = (float) board.getScore(Stone::WHITE) / (float) total;
        std::string barChar = "█";
        for (int i = 0; i < barSize; i++) {
            bar += (1 / (float) barSize) * (i + 1) <= percentage ? whiteColor : blackColor;
            bar += barChar + "\x1b[0m";
        }
        bar += "]";

        if (board.getCurrentPlayer() == Stone::BLACK) {player = "Black / \x1b[38;2;255;0;0mX\x1b[0m";}
        else if (board.getCurrentPlayer() == Stone::WHITE) {player = "White / \x1b[38;2;0;255;0mO\x1b[0m";}

        std::cout << "\n\nCurrent move count: " << runsCount << ". Current turn: " << player << "\n";
        std::cout << "Current score (white/black): (" << whiteColor << board.getScore(Stone::WHITE) << "\x1b[0m/";
        std::cout << blackColor << board.getScore(Stone::BLACK) << "\x1b[0m) " << bar << "\n";
        if (board.passEndsGame()) {
            std::cout << "Passing \x1B[1mDOES\x1b[0m end the game" << std::endl;
        }
        else {
            std::cout << "Passing does \x1b[1;38;2;255;0;0mNOT\x1b[0m end the game" << std::endl;
        }
        printBoard(board);
        std::getline(std::cin, temp);

        // std::vector<Move> legalMoves = board.getLegalMoves();
        std::vector<float> output;

        std::vector<float> boardState;
        std::vector<int> unparsedBoardState = board.getBoardState();
        for (int j : unparsedBoardState) {
            if (j == 0) {boardState.push_back(0);}
            else if (static_cast<int>(board.getCurrentPlayer()) == 1) {
                boardState.push_back(1);
            }
            else {boardState.push_back(-1);}
        }

        boardState.push_back(board.getScore(board.getCurrentPlayer()));
        boardState.push_back(board.getScore(board.getCurrentPlayer() == Stone::WHITE ? Stone::BLACK : Stone::WHITE));
        boardState.push_back(board.passEndsGame() ? 1 : 0);
        output = network.getNetworkOutput(boardState, true, true);

        std::vector<Move> allMoves;

        for (int x = 0; x < board.getBoardSize(); x++) {
            for (int y = 0; y < board.getBoardSize(); y++) {
                allMoves.push_back(Move{x, y, false});
            }
        }
        allMoves.push_back(Move{-1, -1, true});
        
        bool moveWorked = false;
        while (!moveWorked) {
            moveWorked = false;
            int index = 0;
            for (int j = 1; j < output.size(); j++) {
                if (output[j] > output[index]) {
                    index = j;
                }
            }
            output[index] = -1;

            bool isWinning = board.getScore(board.getCurrentPlayer()) > board.getScore(board.getCurrentPlayer() == Stone::WHITE ? Stone::BLACK : Stone::WHITE);
            
            if (board.passEndsGame() && isWinning) {
                moveWorked = board.playMove(Move{-1, -1, true});
            }
            else {
                moveWorked = board.playMove(allMoves[index]);
            }
        }
        runsCount++;
    }

    std::string bar = "[";
    int barSize = 20;
    std::string blackColor = "\x1b[38;2;255;0;0m";
    std::string whiteColor = "\x1b[38;2;0;255;0m";
    float total = board.getScore(Stone::WHITE) + board.getScore(Stone::BLACK);
    float percentage = (float) board.getScore(Stone::WHITE) / (float) total;
    std::string barChar = "█";
    for (int i = 0; i < barSize; i++) {
        bar += (1 / (float) barSize) * (i + 1) <= percentage ? whiteColor : blackColor;
        bar += barChar + "\x1b[0m";
    }
    bar += "]";

    std::string player;
    std::string temp;
    if (board.getCurrentPlayer() == Stone::BLACK) {player = "Black / " + blackColor + "X\x1b[0m";}
    else if (board.getCurrentPlayer() == Stone::WHITE) {player = "White / " + whiteColor + "O\x1b[0m";}

    std::cout << "\n\nFinal move count: " << runsCount;
    std::cout << "\nFinal score (white/black): (\x1b[38;2;255;0;0m" << board.getScore(Stone::WHITE) << "\x1b[0m/";
    std::cout << "\x1b[38;2;0;255;0m" << board.getScore(Stone::BLACK) << "\x1b[0m) " << bar << "\n";
    printBoard(board);
    std::getline(std::cin, temp);
}

void GoTraining::printBoard(GoGame board) const {
    std::vector<int> state = board.getBoardState();
    std::string blackPiece = "\x1b[38;2;255;0;0mX\x1b[0m";
    std::string whitePiece = "\x1b[38;2;0;255;0mO\x1b[0m";
    std::string emptyPiece = ".";
    int size = std::pow(state.size(), 0.5);

    for (int i = 0; i < state.size(); i++) {
        if (i % size == 0 && i != 0) {std::cout << "\n";}
        if (state[i] == 1) {std::cout << blackPiece;}
        else if (state[i] == 2) {std::cout << whitePiece;}
        else {std::cout << emptyPiece;}
    }

    std::cout << std::endl;
}

NeuralNetwork GoTraining::tournamentBracket(const std::vector<NeuralNetwork> networks) const {
    int size = networks.size();
    if (size == 1) {return networks[0];}
    if (size >= 2) {

        std::vector<NeuralNetwork> left;
        std::vector<NeuralNetwork> right;
        for (int i = 0; i < size; i++) {
            if (i + 1 <= size / 2) {left.push_back(networks[i]);}
            else {right.push_back(networks[i]);}
        }

        return runGame(tournamentBracket(left), tournamentBracket(right));
    }

    return runGame(networks[0], networks[1]);
}

NeuralNetwork GoTraining::runGame(const NeuralNetwork& network1, const NeuralNetwork& network2) const {
    int firstWins = 0;

    for (int i = 0; i < 2; i++) {
        GoGame board(size);
        int runsCount = 0;
        while (!board.isGameOver()) {
            // std::vector<Move> legalMoves = board.getLegalMoves();
            std::vector<float> output;

            std::vector<float> boardState;
            std::vector<int> unparsedBoardState = board.getBoardState();
            for (int j : unparsedBoardState) {
                if (j == 0) {boardState.push_back(0);}
                else if (i + 1 == static_cast<int>(board.getCurrentPlayer())) {
                    boardState.push_back(1);
                }
                else {boardState.push_back(-1);}
            }

            boardState.push_back(board.getScore(board.getCurrentPlayer()));
            boardState.push_back(board.getScore(board.getCurrentPlayer() == Stone::WHITE ? Stone::BLACK : Stone::WHITE));
            boardState.push_back(board.passEndsGame() ? 1 : 0);
            if ((i + static_cast<int>(board.getCurrentPlayer())) % 2 == 0) {
                output = network1.getNetworkOutput(boardState, true, true);
            }
            else {
                output = network2.getNetworkOutput(boardState, true, true);
            }

            std::vector<Move> allMoves;

            for (int x = 0; x < board.getBoardSize(); x++) {
                for (int y = 0; y < board.getBoardSize(); y++) {
                    allMoves.push_back(Move{x, y, false});
                }
            }
            allMoves.push_back(Move{-1, -1, true});
            
            bool moveWorked = false;
            while (!moveWorked) {
                moveWorked = false;
                int index = 0;
                for (int j = 1; j < output.size(); j++) {
                    if (output[j] > output[index]) {
                        index = j;
                    }
                }
                output[index] = -1;

                bool isWinning = board.getScore(board.getCurrentPlayer()) > board.getScore(board.getCurrentPlayer() == Stone::WHITE ? Stone::BLACK : Stone::WHITE);
            
                if (board.passEndsGame() && isWinning) {
                    moveWorked = board.playMove(Move{-1, -1, true}); // pass
                }
                else {
                    moveWorked = board.playMove(allMoves[index]);
                }
            }
            runsCount++;
        }

        Stone temp = Stone::BLACK;
        if (i % 2 == 0) {
            temp = Stone::WHITE;
        }

        if (board.getScore(temp) > board.getScore(temp == Stone::BLACK ? Stone::WHITE : Stone::BLACK)) {
            firstWins++;
        }
        else {
            firstWins--;
        }
    }
    return firstWins >= 0 ? network1 : network2;
}