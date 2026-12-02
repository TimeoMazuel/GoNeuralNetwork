
#include "GoTraining.h"
#include <filesystem>

int main() {
    GoTraining training(9, std::vector<int> {100, 150, 100});

    int choice;
    while (true) {
        std::cout << "How to input the network? \n"
                  << "1 - Make random starting network\n"
                  << "2 - input network from file\n";
        std::cin >> choice;

        if (choice == 1) {
            int gameSize;
            int layerCount;
            std::vector<int> layerSizes;
            std::cout << "How large should the game be? (9 results in 9x9)\n";
            std::cin >> gameSize;
            std::cout << "How many hidden layers to have in the system?\n";
            std::cin >> layerCount;

            if (layerCount < 0) {std::cout << "Cannot have negative layer count. \n"; continue;}

            for (int i = 0; i < layerCount; i++) {
                int temp;
                std::cout << "How large should layer " << (i + 1) << " be?\n";
                std::cin >> temp;
                
                if (temp < 1) {std::cout << "Layer size should be at least 1.\n"; break;}

                layerSizes.push_back(temp);
            }
            if (layerSizes.size() < layerCount) {continue;}

            std::cout << "Is this information correct? (y/n)\n"
                      << "Board size: " << gameSize << ". (" << gameSize << "x" << gameSize <<" board)\n";
            for (int i = 0 ; i < layerCount; i++) {
                std::cout << "Layer " << (i + 1) << " has " << layerSizes[i] << " nodes\n";
            }

            std::string confirmation;
            std::cin >> confirmation;
            if (confirmation == "y") {
                training = GoTraining(gameSize, layerSizes);
                break;
            }
        }
        if (choice == 2) {
            std::string filename;
            std::cout << "What is the filename?\n";
            std::cin >> filename;

            if (!std::filesystem::exists(filename)) {
                std::cout << "File " << filename << " does not exist.\n";
                continue;
            }

            else {
                try {
                    training = GoTraining(filename);
                    break;
                }
                catch (std::exception e) {
                    std::cout << "Failed to get network from file.\n";
                }
            }
        }
    }
    

    
    if (std::filesystem::exists("../../../trainedNetwork.csv")) {
        training = GoTraining("../../../trainedNetwork.csv");
    }

    while (true) {

        std::cout << "What do you want to do? \n";
        std::cout << "1 - train the network \n";
        std::cout << "2 - print mock game \n";
        std::cout << "3 - quit \n";
        std::cin >> choice;

        if (choice == 1) {
            int amount;
            int saveInterval;
            int batchSize;
            float randomnessVariance;
            std::string filename;

            std::cout << "How many generations do you want to run?\n";
            std::cin >> amount;
            std::cout << "How often do you want to save (ie, if 10, will save to file every 10 generations)?\n";
            std::cin >> saveInterval;
            std::cout << "What is the batch size (ie, if batch size is 10, every generation, will get best of 10 randomized networks)?\n";
            std::cin >> batchSize;
            std::cout << "What is the randomness variance (ie, if 1.0, a value of 2.5 will randomize to somewhere between 1.5 and 3.5)?\n";
            std::cin >> randomnessVariance;
            std::cout << "What file to save to?\n";
            std::cin >> filename;
            training.Train(amount, saveInterval, batchSize, randomnessVariance, filename);
        }
        if (choice == 2) {
            training.printMockGame();
        }
        if (choice == 3) {break;}
    }

};