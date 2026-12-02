/**
 * @file NeuralNetworkTests.cpp
 * @brief test the implementation of the neural network ADT
 */

#include "NeuralNetwork.h"
#include <gtest/gtest.h>

TEST(Factory, TestPredefinedData) {
    NeuralNetworkFactory factory;

    std::vector<LayerData> layers;
    std::vector<float> data11 {0.1, 0.2};
    std::vector<float> data12 {0.3, 0.4};
    std::vector<std::vector<float>> weights1 = {data11, data12};
    std::vector<float> biases1 {0.5, 0.6};
    LayerData data1 {weights1, biases1};
    std::vector<float> data21 {0.7, 0.8};
    std::vector<float> data22 {0.9, 1.0};
    std::vector<std::vector<float>> weights2 = {data21, data22};
    std::vector<float> biases2 {1.1, 1.2};
    LayerData data2 {weights2, biases2};

    std::vector<LayerData> layerData = {data1, data2};

    NeuralNetwork network = factory.makeNetworkFromPredefinedInputs(layerData);

    LayerData data = network.getNodeDataAtLayer(1);
    EXPECT_FLOAT_EQ(data.weights.at(0).at(0), 0.1);
    EXPECT_FLOAT_EQ(data.weights.at(0).at(1), 0.2);
    EXPECT_FLOAT_EQ(data.weights.at(1).at(0), 0.3);
    EXPECT_FLOAT_EQ(data.weights.at(1).at(1), 0.4);
    EXPECT_FLOAT_EQ(data.biases.at(0), 0.5);
    EXPECT_FLOAT_EQ(data.biases.at(1), 0.6);

    data = network.getNodeDataAtLayer(2);
    EXPECT_FLOAT_EQ(data.weights.at(0).at(0), 0.7);
    EXPECT_FLOAT_EQ(data.weights.at(0).at(1), 0.8);
    EXPECT_FLOAT_EQ(data.weights.at(1).at(0), 0.9);
    EXPECT_FLOAT_EQ(data.weights.at(1).at(1), 1.0);
    EXPECT_FLOAT_EQ(data.biases.at(0), 1.1);
    EXPECT_FLOAT_EQ(data.biases.at(1), 1.2);
}

TEST(NeuralNetworkSize, PredefinedDataSize) {
    NeuralNetworkFactory factory;

    std::vector<LayerData> layers;
    std::vector<float> data11 {0.1, 0.2};
    std::vector<float> data12 {0.3, 0.4};
    std::vector<std::vector<float>> weights1 = {data11, data12};
    std::vector<float> biases1 {0.5, 0.6};
    LayerData data1 {weights1, biases1};
    std::vector<float> data21 {0.7, 0.8};
    std::vector<float> data22 {0.9, 1.0};
    std::vector<std::vector<float>> weights2 = {data21, data22};
    std::vector<float> biases2 {1.1, 1.2};
    LayerData data2 {weights2, biases2};

    std::vector<LayerData> layerData = {data1, data2};

    NeuralNetwork network = factory.makeNetworkFromPredefinedInputs(layerData);

    EXPECT_EQ(network.getNetworkSize(), 3);
}

TEST(NeuralNetworkOutput, InvalidInputTest) {
    NeuralNetworkFactory factory;

    std::vector<LayerData> layers;
    std::vector<float> data11 {0.1, 0.2};
    std::vector<float> data12 {0.3, 0.4};
    std::vector<std::vector<float>> weights1 = {data11, data12};
    std::vector<float> biases1 {0.5, 0.6};
    LayerData data1 {weights1, biases1};
    std::vector<float> data21 {0.7, 0.8};
    std::vector<float> data22 {0.9, 1.0};
    std::vector<std::vector<float>> weights2 = {data21, data22};
    std::vector<float> biases2 {1.1, 1.2};
    LayerData data2 {weights2, biases2};

    std::vector<LayerData> layerData = {data1, data2};

    NeuralNetwork network = factory.makeNetworkFromPredefinedInputs(layerData);

    EXPECT_ANY_THROW(network.getNetworkOutput({0.1, 0.1, 0.1}, true, true));
}

TEST(NeuralNetworkFile, SaveToFileTest) {
    NeuralNetworkFactory factory;

    std::vector<LayerData> layers;
    std::vector<float> data11 {0.1, 0.2};
    std::vector<float> data12 {0.3, 0.4};
    std::vector<std::vector<float>> weights1 = {data11, data12};
    std::vector<float> biases1 {0.5, 0.6};
    LayerData data1 {weights1, biases1};
    std::vector<float> data21 {0.7, 0.8};
    std::vector<float> data22 {0.9, 1.0};
    std::vector<std::vector<float>> weights2 = {data21, data22};
    std::vector<float> biases2 {1.1, 1.2};
    LayerData data2 {weights2, biases2};

    std::vector<LayerData> layerData = {data1, data2};

    NeuralNetwork network = factory.makeNetworkFromPredefinedInputs(layerData);

    EXPECT_NO_THROW(network.saveNetworkToFile("../../test.csv"));

    EXPECT_NO_THROW(factory.getNetworkFromFile("../../test.csv"));

    NeuralNetwork network1 = factory.getNetworkFromFile("../../test.csv");
    
    EXPECT_NO_THROW(network1.saveNetworkToFile("../../test1.csv"));

    std::ifstream network1Stream("../../test.csv");
    std::ifstream network2Stream("../../test1.csv");

    std::string output1;
    std::string output2;
    while (std::getline(network1Stream, output1)) {
        std::getline(network2Stream, output2);
        EXPECT_EQ(output1, output2);
    }
    EXPECT_FALSE(std::getline(network2Stream, output2));
}

TEST(NeuralNetworkFile, UnevenSaveToFileTest) {
    NeuralNetworkFactory factory;

    std::vector<LayerData> layers;
    std::vector<float> data11 {0.1, 0.2};
    std::vector<float> data12 {0.3, 0.4};
    std::vector<std::vector<float>> weights1 = {data11, data12};
    std::vector<float> biases1 {0.5, 0.6, 1.3};
    LayerData data1 {weights1, biases1};
    std::vector<float> data21 {0.7, 0.8};
    std::vector<float> data22 {0.9, 1.0};
    std::vector<float> data23 {1.4, 1.5};
    std::vector<std::vector<float>> weights2 = {data21, data22, data23};
    std::vector<float> biases2 {1.1, 1.2};
    LayerData data2 {weights2, biases2};

    std::vector<LayerData> layerData = {data1, data2};

    NeuralNetwork network = factory.makeNetworkFromPredefinedInputs(layerData);

    EXPECT_NO_THROW(network.saveNetworkToFile("../../test.csv"));

    EXPECT_NO_THROW(factory.getNetworkFromFile("../../test.csv"));

    NeuralNetwork network1 = factory.getNetworkFromFile("../../test.csv");
    
    EXPECT_NO_THROW(network1.saveNetworkToFile("../../test1.csv"));

    std::ifstream network1Stream("../../test.csv");
    std::ifstream network2Stream("../../test1.csv");

    std::string output1;
    std::string output2;
    while (std::getline(network1Stream, output1)) {
        std::getline(network2Stream, output2);
        EXPECT_EQ(output1, output2);
    }
    EXPECT_FALSE(std::getline(network2Stream, output2));
}

TEST(Factory, CreateRandomNetworkTest) {
    NeuralNetworkFactory factory;

    std::vector<int> sizes {2, 5, 4, 3};

    NeuralNetwork network = factory.makeRandomNetwork(sizes);

    network.saveNetworkToFile("../../../test.csv");

    for (int i = 1; i < sizes.size(); i++) {
        EXPECT_EQ(sizes[i], network.getNodeDataAtLayer(i).biases.size());
    }
}

TEST(NeuralNetworkOutput, TwoNodeTest) {
    NeuralNetworkFactory factory;

    // This should, in effect, return the input plus 2
    std::vector<std::vector<float>> weights1;
    weights1.push_back(std::vector<float> {1});
    std::vector<float> biases1 {2};
    LayerData layer;
    
    layer.weights = weights1;
    layer.biases = biases1;

    std::vector<LayerData> layers {layer};

    NeuralNetwork network = factory.makeNetworkFromPredefinedInputs(layers);

    for (float i = -5; i < 5; i++) {
        EXPECT_EQ(network.getNetworkOutput(std::vector<float> {i}, false, false)[0], i + 2);
    }
}

TEST(NeuralNetworkOutput, ThreeNodeTest) {
    NeuralNetworkFactory factory;

    // This should, in effect, return the input plus 5
    std::vector<std::vector<float>> weights1;
    weights1.push_back(std::vector<float> {1});
    std::vector<float> biases1 {2};
    LayerData layer;
    layer.weights = weights1;
    layer.biases = biases1;

    std::vector<std::vector<float>> weights2;
    weights2.push_back(std::vector<float> {1});
    std::vector<float> biases2 {3};
    LayerData layer1;
    
    layer1.weights = weights2;
    layer1.biases = biases2;

    std::vector<LayerData> layers {layer, layer1};

    NeuralNetwork network = factory.makeNetworkFromPredefinedInputs(layers);

    for (float i = -5; i < 5; i++) {
        EXPECT_EQ(network.getNetworkOutput(std::vector<float> {i}, false, false)[0], (i + 5));
    }
}

TEST(NeuralNetworkRandomize, RandomizeTest) {
    NeuralNetworkFactory factory;

    std::vector<LayerData> layers;
    std::vector<float> data11 {0.1, 0.2};
    std::vector<float> data12 {0.3, 0.4};
    std::vector<std::vector<float>> weights1 = {data11, data12};
    std::vector<float> biases1 {0.5, 0.6};
    LayerData data1 {weights1, biases1};
    std::vector<float> data21 {0.7, 0.8};
    std::vector<float> data22 {0.9, 1.0};
    std::vector<std::vector<float>> weights2 = {data21, data22};
    std::vector<float> biases2 {1.1, 1.2};
    LayerData data2 {weights2, biases2};

    std::vector<LayerData> layerData = {data1, data2};

    NeuralNetwork network = factory.makeNetworkFromPredefinedInputs(layerData);

    EXPECT_NO_THROW(network.saveNetworkToFile("../../test.csv"));

    NeuralNetwork network1 = network.getRandomizedNetwork(0);
    
    EXPECT_NO_THROW(network1.saveNetworkToFile("../../test1.csv"));

    std::ifstream network1Stream("../../test.csv");
    std::ifstream network2Stream("../../test1.csv");

    std::string output1;
    std::string output2;
    while (std::getline(network1Stream, output1)) {
        std::getline(network2Stream, output2);
        EXPECT_EQ(output1, output2);
    }
    EXPECT_FALSE(std::getline(network2Stream, output2));
}