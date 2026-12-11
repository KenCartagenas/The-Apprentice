#pragma once
#include <vector>
#include "Neuron.h"

class Layer {
private:
    std::vector<Neuron> neurons;
    std::string activation;

public:
    Layer(int neuronNums, int inputs, std::string activation) : activation(activation) {
        for (int i = 0; i < neuronNums; i++) {
            Neuron neuron(inputs);
            neurons.push_back(neuron);
        }

    }
    std::vector<float> forward(std::vector<float> num);
    void Layer::backward(std::vector<float>& delta, float learningRate);
};