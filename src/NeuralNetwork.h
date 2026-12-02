/**
 * @file NeuralNetwork.h
 */

#include <vector>
#include <string>
#include <stdexcept>
#include <fstream>
#include <random>
#include <cmath>

#ifndef NEURAL_NETWORK_H_
#define NEURAL_NETWORK_H_

struct LayerData{
    std::vector<std::vector<float>> weights;
    std::vector<float> biases;
};

class NeuralNetwork {
    public:
        NeuralNetwork(const NeuralNetwork& network);

        NeuralNetwork(std::vector<int> layerSizes);
        /**
         * @param[in] inputs the inputs of the system. MUST be equal to the number of input nodes.
         * 
         * @throws if the input size does not match network input size.
         * 
         * @returns a list of outputs after running the entire system
         */
        std::vector<float> getNetworkOutput(const std::vector<float>& inputs, const bool& useSigmoid,  const bool& softMaxOutput) const;

        /**
         * @param[in] layer the layer to get the data of. Cannot get data of input layer, as it has no weights or biases
         * 
         * @throws if the index is out of bounds
         * 
         * @returns the layer data of the layer at the specified index
         */
        LayerData getNodeDataAtLayer(const int& layer) const;

        /**
         * @param[in] range the range of the randomization. inputting 1 will make the range anywhere between -1 and 1. Must be a positive number.
         * 
         * @brief takes all of the current weights and biases from the current randomized network and edits them using the
         * randomization parameter. This is used for Darwinism based training.
         * 
         * @throws if the range is 0 or lower
         * 
         * @returns a randomized network
         */
        NeuralNetwork getRandomizedNetwork(const float& range) const;

        /**
         * @param[in] filename the file to write the neural network to. HAS to be a csv file.
         * 
         * @throws if the filename extension is not csv
         */    
        void saveNetworkToFile(const std::string& filename) const;

        /**
         * @returns how many layers the network has, including the input layer
         */
        int getNetworkSize() const;

    private: 
        std::vector<LayerData> layers;

        /**
         * Note that, since the input layer has no layer do to math with, it itself has no weights nor biases.
         * Because of this, its unnecessary to remember anything other than its size
         */
        int inputLayerSize;

        NeuralNetwork(const std::vector<LayerData>& data);
        NeuralNetwork();

        /**
         * @param[in] input the input floats of the previous layer
         * @param[in] layer the layer data to do the math with
         */
        std::vector<float> singularLayerMath(const std::vector<float>& input, const LayerData& layer) const;

        /**
         * @param[in] input the input float of the previous layer
         * @param[in] layerIndex the index of the layer of which to do math with
         */
        std::vector<float> singularLayerMath(const std::vector<float>& input, const int& layerIndex) const;

        /**
         * @param[in] input the number to do the sigmoid function on
         * 
         * @brief This is used for the inbetween layers of the network, to make sure that there are no negatives in the function
         */
        float sigmoid(const float& input) const;

        /**
         * @param[in] input the list of numbers to perform softmax on
         * 
         * @brief this will alter the inputted vector and turn it into softmax, so that the sum of all numbers is 1 and no number is below 1
         */
        void softMax(std::vector<float>& input) const;

        int getNumbersInString(const std::string& data) const;
    
    friend class NeuralNetworkFactory;
};

class NeuralNetworkFactory {
    public:
        /**
         * @param[in] layers the length of all of the layers. index 0 will be input, and anything between 0 and the end will be hidden layers.
         * 
         * @throws if the length of any of the layers is 0 or if the length of the vector is 2 or less.
         */    
        NeuralNetwork makeRandomNetwork(const std::vector<int>& layers);

        /**
         * @param[in] filename the file to get the network from. MUST be a csv file.
         * 
         * @throws if the file does not exist
         */    
        NeuralNetwork getNetworkFromFile(const std::string& filename);

        /**
         * @param[in] knownData the data of every layer. Must be of at least length 1. Everything from index 0 to the second to last element are hidden layers. The last
         * element is the output layer.
         * 
         * @throws if the length of the vector is less than 1
         */    
        NeuralNetwork makeNetworkFromPredefinedInputs(const std::vector<LayerData>& knownData);
    
    private:
        int getNumberInString(const std::string& data) const;
        std::vector<std::string> split(std::string& text, const char& character) const;
};

#endif