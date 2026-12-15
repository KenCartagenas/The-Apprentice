#pragma once
#include <vector>
#include "Neuron.h"

class Layer {
private:
    std::vector<Neuron> neurons;
    std::string activation;
    std::vector<float> cachedInputs;
    std::vector<float> preActivationScores;
    std::vector<float> postActivationScores;

public:
    Layer(int neuronNums, int inputs, std::string activation) : activation(activation) {
        for (int i = 0; i < neuronNums; i++) {
            Neuron neuron(inputs);
            neurons.push_back(neuron);
        }
    }
    std::vector<float> forward(std::vector<float> num);
    std::vector<float> backward(std::vector<float>& delta, float learningRate);
};