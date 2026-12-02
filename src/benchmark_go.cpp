#include "GoGame.h"
#include <chrono>
#include <iostream>
#include <unordered_map>
#include <tuple>
#include <random>
#include <fstream>

int main() {
    constexpr int repeats = 1000;
    constexpr int minAvg = 50;

    for (int size : {9}) {
        std::size_t totalMoves = 0;

        std::unordered_map<int, std::tuple<float, int>> totalGetLegalMove;
        std::unordered_map<int, std::tuple<float, int>> totalPlayMove;

        std::random_device ran;
        std::mt19937 gen(ran());
        
        for (int i = 0; i < repeats; ++i) {

            if (i % (repeats / 50) == 0) {
                std::cout << i << std::endl;
            }
            
            int moves = 0;
            GoGame game(size);
            while (!game.isGameOver()) {
                int legalMoves = 0;

                auto start = std::chrono::steady_clock::now();
                legalMoves = game.getLegalMoves().size();
                auto stop = std::chrono::steady_clock::now();
                if (!totalGetLegalMove.contains(moves)) {
                    totalGetLegalMove[moves] = std::tuple<float, int> {0,0};
                }
                
                std::get<0>(totalGetLegalMove[moves]) += std::chrono::duration_cast<std::chrono::nanoseconds>(stop - start).count();
                std::get<1>(totalGetLegalMove[moves]) += 1;

                std::uniform_int_distribution<int> dist(0, legalMoves - 1);

                auto legalMovesList = game.getLegalMoves();

                start = std::chrono::steady_clock::now();
                auto choice = dist(gen);
                game.playMove(legalMovesList[choice]);
                stop = std::chrono::steady_clock::now();
                if (!totalPlayMove.contains(moves)) {
                    totalPlayMove[moves] = std::tuple<float, int> {0,0};
                }
                
                std::get<0>(totalPlayMove[moves]) = std::get<0>(totalPlayMove[moves]) + std::chrono::duration_cast<std::chrono::nanoseconds>(stop - start).count();
                std::get<1>(totalPlayMove[moves]) = std::get<1>(totalPlayMove[moves]) + 1;
                moves++;
            }
        }

        for (auto i : totalGetLegalMove) {
            if (std::get<1>(i.second) < minAvg) {continue;}
            std::cout << "Board size " << size
                      << " Getting Legal moves. For move count of :\t" 
                      << i.first << " Average nanoseconds:\t" 
                      << std::to_string(std::get<0>(i.second) / std::get<1>(i.second))
                      << " total attempts: " << std::get<1>(i.second) << std::endl;
        }

        for (auto i : totalPlayMove) {
            if (std::get<1>(i.second) < minAvg) {continue;}
            std::cout << "Board size " << size
                      << " Playing move. For move count of :\t" 
                      << i.first << " Average nanoseconds:\t" 
                      << std::to_string(std::get<0>(i.second) / std::get<1>(i.second))
                      << " total attempts: " << std::get<1>(i.second) << std::endl;
        }
    }
}