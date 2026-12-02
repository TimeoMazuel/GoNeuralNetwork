/**
 * @file GoTraining.h
 * 
 * @brief the implementation specifications for training a go neural network
 */

#include "GoGame.h"
#include "NeuralNetwork.h"
#include <iostream>

class GoTraining {

    public:
        /**
         * @param[in] boardSize the size of the board. 9 would give a 9x9 board. Must be at least 2.
         * @param[in] layerSizes the size of each HIDDEN layer in the board. Automatically makes the input layer.
         */
        GoTraining(const int& boardSize, const std::vector<int> layerSizes);

        /**
         * @param[in] filename the filename to get the network from.
         * 
         * @brief gets the network from the stated file
         * @throws if the file does not exist
         */
        GoTraining(const std::string& filename);

        /**
         * @param[in] amount the amount of generations to do
         * @param[in] saveInterval how many generations between each save to file
         * @param[in] batchSize for the tournament bracket, how many neural networks to compare
         * @param[in] randomnessVariance the variance when making a random network
         * @param[in] filename the name of the file to save to save to
         * 
         * @throws std::out_of_range if randomnessVariance is 0 or lower
         * @throws std::out_of_range if batchSize is 1 or lower
         * @throws std::out_of_range if amount is 0 or lower
         */
        void Train(const int& amount, const int& saveInterval, const int& batchSize, const float& randomnessVariance, const std::string filename);

        /** @brief prints a mock game to the console */
        void printMockGame() const;

    private:
        NeuralNetwork network;
        int size;

        /**
         * @param[in] networks
         * 
         * @brief puts all of the network in a tournament style bracket and returns the best one. Recursive.
         * 
         * @returns the best of all the neural networks
         */
        NeuralNetwork tournamentBracket(const std::vector<NeuralNetwork> networks) const;
        NeuralNetwork runGame(const NeuralNetwork& network1, const NeuralNetwork& network2) const;
        void printBoard(GoGame board) const;
};