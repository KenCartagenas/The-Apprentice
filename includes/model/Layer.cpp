#include "Layer.h"
#include <iostream>
#include <cmath>

std::vector<float> Layer::forward(std::vector<float> num) {
    std::vector<float> forwardOutput;
    forwardOutput.reserve(neurons.size());
    for (int i = 0; i < neurons.size(); i++) {
        float output = 0.0f;
        for (int j = 0; j < neurons[i].getInputs(); j++) {
            output += num[j] * neurons[i].getWeight(j);
            std::cout<< "Weight: " << neurons[i].getWeight(j) << ' ';
        }
        output += neurons[i].getBias();
        std::cout << "Bias: " << neurons[i].getBias() << std::endl;
        if (activation == "relu") {
            output = std::fmax(0.0f, output);
        }
        forwardOutput.push_back(std::fmax(0.0f, output));
    }
    std::cout << "\n\n";
    return forwardOutput;
}

void Layer::backward(std::vector<float>& delta, float learningRate) {
    
}