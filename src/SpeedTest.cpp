
#include "NeuralNetwork.h"
#include <string>
#include <chrono>
#include <iostream>

std::string getAmountOfSpaces(float number, float max) {
    int amount1 = 0;
    for (char i : std::to_string(max)) {
        if (i == '.') {break;}
        amount1++;
    }

    int amount2 = 0;
    for (char i : std::to_string(number)) {
        if (i == '.') {break;}
        amount2++;
    }

    std::string zeros;
    for (int i = 0; i < amount1 - amount2; i++) {
        zeros += " ";
    }

    return zeros;
}

int main(int argc, char* argv[]) {

    NeuralNetworkFactory factory;

    std::random_device ran;
    std::mt19937 gen(ran());
    std::uniform_real_distribution<float> dist(-5.0f, 5.0f);

    int amount;
    int temp;
    int layers;
    std::vector<int> layerSizes;
    std::cout << "How many layers? \n>";
    std::cin >> layers;

    for (int i = 0; i < layers; i++) {
        std::cout << "What is the size of layer " << (i + 1) << "? \n>";
        std::cin >> temp;
        layerSizes.push_back(temp);
    }

    std::cout << "How many attempts to average? \n>";
    std::cin >> amount;

    NeuralNetwork network = factory.makeRandomNetwork(layerSizes);

    std::vector<float> outputs;

    float total = 0;
    for (int _ = 0; _ < amount; _++) {
        std::vector<float> temp;
        for (int i = 0; i < layerSizes[0]; i++) {
            temp.push_back(dist(gen));
        }
        auto start = std::chrono::steady_clock::now();
        auto result = network.getNetworkOutput(temp, true, true);
        auto end = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
        total += elapsed.count();
    }
    outputs.push_back(total / amount);

    total = 0;  
    for (int _ = 0; _ < amount; _++) {
        std::vector<float> temp;
        for (int i = 0; i < layerSizes[0]; i++) {
            temp.push_back(dist(gen));
        }
        auto start = std::chrono::steady_clock::now();
        auto result = network.getNetworkOutput(temp, true, false);
        auto end = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
        total += elapsed.count();
    }
    outputs.push_back(total / amount);

    total = 0;
    for (int _ = 0; _ < amount; _++) {
        std::vector<float> temp;
        for (int i = 0; i < layerSizes[0]; i++) {
            temp.push_back(dist(gen));
        }
        auto start = std::chrono::steady_clock::now();
        auto result = network.getNetworkOutput(temp, false, true);
        auto end = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
        total += elapsed.count();
    }
    outputs.push_back(total / amount);

    total = 0;
    for (int _ = 0; _ < amount; _++) {
        std::vector<float> temp;
        for (int i = 0; i < layerSizes[0]; i++) {
            temp.push_back(dist(gen));
        }
        auto start = std::chrono::steady_clock::now();
        auto result = network.getNetworkOutput(temp, false, false);
        auto end = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
        total += elapsed.count();
    }
    outputs.push_back(total / amount);

    total = 0;    
    for (int _ = 0; _ < amount; _++) {
        auto start = std::chrono::steady_clock::now();
        auto result = network.getRandomizedNetwork(5);
        auto end = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
        total += elapsed.count();
    }
    outputs.push_back(total / amount);

    // outputs.push_back(std::pow(10, 9));
    float biggest = 0;
    for (float i : outputs) {if (i > biggest) {biggest = i;}}

    std::cout << "\nAll are in nanoseconds.\n";
    
    std::cout << "Average time to get output with sigmoid and soft max:\t\t" << std::to_string(outputs[0] / std::pow(10,9)) << " Raw:\t" << std::to_string(outputs[0]) << std::endl;
    std::cout << "Average time to get output with sigmoid:\t\t\t" << std::to_string(outputs[1] / std::pow(10,9)) << " Raw:\t" << std::to_string(outputs[1]) << std::endl;
    std::cout << "Average time to get output with softmax:\t\t\t" << std::to_string(outputs[2] / std::pow(10,9)) << " Raw:\t" << std::to_string(outputs[2]) << std::endl;
    std::cout << "Average time to get output with neither sigmoid nor softmax:\t" << std::to_string(outputs[3] / std::pow(10,9)) << " Raw:\t" << std::to_string(outputs[3]) << std::endl;
    std::cout << "Average time to get randomized network:\t\t\t\t" << std::to_string(outputs[4] / std::pow(10,9)) << " Raw:\t" << std::to_string(outputs[4]) << std::endl;
}