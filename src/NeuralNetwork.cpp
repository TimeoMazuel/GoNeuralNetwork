/**
 * @file NeuralNetwork.cpp
 * @brief defines the creation of a neural network
 */

#include "NeuralNetwork.h"
#include <list>

int getNumbersOfString(std::string data) {
    std::string count;
    for (char i : data) {
        if (std::isdigit(i)) {count += i;}
    }
    return std::stoi(count);
}

std::vector<float> NeuralNetwork::getNetworkOutput(const std::vector<float>& inputs, const bool& useSigmoid, const bool& softMaxOutput) const {

    std::vector<float> currentData = inputs;

    if (inputs.size() != inputLayerSize) {
        throw std::invalid_argument("The length of the inputs list does not match the length of the networks input list!");
    }

    for (int i = 0; i < layers.size(); i++) {
        currentData = singularLayerMath(currentData, layers[i]);

        if (useSigmoid && (i < layers.size() - 1 || !softMaxOutput)) {
            for (int j = 0; j < currentData.size(); j++) {
                currentData[j] = sigmoid(currentData[j]);
            } 
        }

        if (softMaxOutput) {softMax(currentData);}
    }

    return currentData;
}; 

float NeuralNetwork::sigmoid(const float& input) const {return 1 / (1 + std::pow(std::numbers::e, -input));}

void NeuralNetwork::softMax(std::vector<float>& input) const {
    float sum = 0;
    for (float i : input) {sum += std::pow(std::numbers::e, i);}

    for (int i = 0; i < input.size(); i++) {
        input[i] = std::pow(std::numbers::e, input[i]) / sum;
    }
}

LayerData NeuralNetwork::getNodeDataAtLayer(const int& layer) const {
    if (layer == 0) {
        throw std::out_of_range("Cannot get data of input layer as it has no weights or biases!");
    }
    if (layer < 0 || layer > getNetworkSize()) {
        throw std::out_of_range("Network does not have specified amount of layers!");
    }

    return layers.at(layer - 1);
};

NeuralNetwork NeuralNetwork::getRandomizedNetwork(const float& range) const {

    NeuralNetwork network;

    std::vector<LayerData> layersData;
    std::random_device ran;
    std::mt19937 gen(ran());
    std::uniform_real_distribution<float> dist(-range, range);

    for (const LayerData i : layers) {

        LayerData newLayer;

        for (float j : i.biases) {
            newLayer.biases.push_back(j + dist(gen));
        }

        for (std::vector<float> j : i.weights) {

            std::vector<float> temp;

            for (float k : j) {temp.push_back(k + dist(gen));}

            newLayer.weights.push_back(temp);
        }

        network.layers.push_back(newLayer);
    } 

    network.inputLayerSize = inputLayerSize;
    
    return network;
};

NeuralNetwork::NeuralNetwork(std::vector<int> layerSizes) {
    NeuralNetworkFactory factory;
    NeuralNetwork network = factory.makeRandomNetwork(layerSizes);
    layers = network.layers;
    inputLayerSize = network.inputLayerSize;
}

NeuralNetwork::NeuralNetwork(const NeuralNetwork& network) {

    inputLayerSize = network.inputLayerSize;

    std::vector<LayerData> layers1;

    for (auto i : network.layers) {
        LayerData temp;

        for (float j : i.biases) {
            temp.biases.push_back(j);
        }
        for (std::vector<float> j : i.weights) {
            std::vector<float> temp1;
            for (float k : j) {
                temp1.push_back(k);
            }
            temp.weights.push_back(temp1);
        }
        layers1.push_back(temp);
    }
    layers = layers1;
}

void NeuralNetwork::saveNetworkToFile(const std::string& filename) const {
    if (!filename.ends_with(".csv")) {
        throw std::invalid_argument("File MUST be a csv!");
    }

    std::ofstream file(filename);

    if (!file.is_open()) {
        throw std::invalid_argument("Could not open file!");
    }

    file.clear();

    std::string line1 = "";
    for (int i = 0; i < layers.size() - 1; i++) {
        for (int j = 0; j < layers[i].weights.size(); j++) {
            line1 += "layer" + std::to_string(i + 1) + "weights" + std::to_string(j + 1) + ",";
        }
        line1 += "layer" + std::to_string(i + 1) + "Biases,";
    }

    for (int j = 0; j < layers[layers.size() - 1].weights.size(); j++) {
        line1 += "outputLayerWeights" + std::to_string(j + 1) + ",";
    }
    line1 += "outputLayerBiases";
    file << line1 << std::endl;

    bool hasData = true;
    int index = 0;
    while (hasData) {
        hasData = false;
        std::string line = "";

        for (LayerData i : layers) {
            for (std::vector<float> weight : i.weights) {
                if (weight.size() > index) {
                    line += std::to_string(weight[index]);
                    hasData = true;
                }
                line += ",";
            }
            if (i.biases.size() > index) {
                line += std::to_string(i.biases[index]);
                hasData = true;
            }
            line += ",";
        }

        index++;
        if (hasData) {file << line << std::endl;}
    }

    file.close();
};

int NeuralNetwork::getNetworkSize() const {return 1 + layers.size();};

NeuralNetwork::NeuralNetwork(const std::vector<LayerData>& data) {}
NeuralNetwork::NeuralNetwork() {}

std::vector<float> NeuralNetwork::singularLayerMath(const std::vector<float>& input, const LayerData& layer) const {
    int nodesAmount = layer.biases.size();
    float amount;
    std::vector<float> result(nodesAmount);
    std::vector<float> weights;

    for (int i = 0; i < nodesAmount; i++) {
        amount = layer.biases[i];
        weights = layer.weights[i];

        for (int j = 0; j < input.size(); j++) {amount += input[j] * weights[j];}

        result[i] = amount;
    }

    return result;
}

std::vector<float> NeuralNetwork::singularLayerMath(const std::vector<float>& input, const int& layerIndex) const {
    return singularLayerMath(input, getNodeDataAtLayer(layerIndex));
}

NeuralNetwork NeuralNetworkFactory::makeRandomNetwork(const std::vector<int>& layers) {
    NeuralNetwork network;

    std::vector<LayerData> layersData;
    std::random_device ran;
    std::mt19937 gen(ran());
    std::uniform_real_distribution<float> dist(-1.0f, 1.0f);

    for (int i = 0; i < layers.size() - 1; i++) {
        LayerData data;
        int prev_size = layers[i];
        int current_size = layers[i + 1];

        data.biases = std::vector<float>();
        data.weights = std::vector<std::vector<float>>();

        for (int j = 0; j < current_size; j++) {
            data.biases.push_back(dist(gen));
        }

        for (int j = 0; j < current_size; j++) {
            std::vector<float> temp;
            for (int k = 0; k < prev_size; k++) {
                temp.push_back(dist(gen));
            }
            data.weights.push_back(temp);
        }
        layersData.push_back(data);
    }

    network.layers = layersData;
    network.inputLayerSize = layers[0];

    return network;
};

NeuralNetwork NeuralNetworkFactory::getNetworkFromFile(const std::string& filename) {
    if (!filename.ends_with(".csv")) {
        throw std::invalid_argument("Filename must have the file extension .csv!");
    }
    
    int layerCount;
    std::ifstream stream(filename);

    if (!stream.is_open()) {
        throw std::invalid_argument("File does not exist!");
    }

    NeuralNetwork network;

    #pragma region Get layer size
    std::string output;
    std::getline(stream, output);

    std::vector<std::string> data = split(output, ',');

    std::string lastLayer;
    int index = data.size() - 1;
    while (data.at(index).starts_with("output")) {
        index--;
    }
    layerCount = getNumberInString(data.at(index)) + 1;
    #pragma endregion

    std::vector<int> layerSizes;
    index = data.size() - 1;
    for (int i = 0; i < layerCount; i++) {
        while (!data.at(index).ends_with("Biases")) {
            index--;
        }

        index--;

        layerSizes.insert(layerSizes.begin(), getNumberInString(data.at(index).substr(7)));
    }

    std::vector<LayerData> resultingLayers;
    for (int i = 0; i < layerCount; i++) {

        std::vector<std::vector<float>> weights;

        for (int j = 0; j < layerSizes.at(i); j++) {
            weights.push_back(std::vector<float>());
        }

        resultingLayers.push_back(LayerData(weights, std::vector<float>()));
    }

    while (std::getline(stream, output)) {
        
        std::vector<std::string> splitted = split(output, ',');
        int index = 0;
        for (int i = 0; i < resultingLayers.size(); i++) {
            for (int j = 0; j < resultingLayers[i].weights.size(); j++) {
                if (splitted[index] != "") {
                    resultingLayers[i].weights[j].push_back(std::stof(splitted[index]));
                }
                index++;
            }
            if (splitted[index] != "") {
                resultingLayers[i].biases.push_back(std::stof(splitted[index]));
            }
            index++;
        }
    }

    network.layers = resultingLayers;
    network.inputLayerSize = resultingLayers[0].weights[0].size();

    return network;
};

int NeuralNetworkFactory::getNumberInString(const std::string& data) const {
    std::string count;
    for (char i : data) {
        if (std::isdigit(i)) {count += i;}
    }
    if (count == "") {throw std::invalid_argument("String has no valid numbers!");}
    return std::stoi(count);
}

std::vector<std::string> NeuralNetworkFactory::split(std::string& text, const char& character) const {
    std::string buffer;
    std::vector<std::string> result;
    bool lastMoveWasAdd = false;
    for (char i : text) {
        if (i != character) {
            buffer += i;
            lastMoveWasAdd = false;
        }
        else {
            result.push_back(buffer);
            buffer = "";
            lastMoveWasAdd = true;
        }
    }
    if (!lastMoveWasAdd) {result.push_back(buffer);}
    return result;
}

NeuralNetwork NeuralNetworkFactory::makeNetworkFromPredefinedInputs(const std::vector<LayerData>& knownData) {
    NeuralNetwork network;
    network.inputLayerSize = knownData.at(0).weights[0].size();
    network.layers = knownData;
    return network;
};