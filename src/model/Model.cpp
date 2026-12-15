#include "../../includes/model/Model.h"
#include <iostream>
#include <algorithm>
#include <cmath>

std::vector<std::pair<std::string, float>> NeuralNetworkModel::forward(std::vector<float> num) {
    std::vector<float> output = num;
    for (int i = 0; i < layers.size(); i++) {
        output = layers[i].forward(output);
    }
    softmax(output);
    std::vector<std::pair<std::string, float>> result;
    for (int i = 0; i < output.size(); i++) {
        result.push_back(std::make_pair(outputs[i], output[i]));
    }
    return result;
}

float NeuralNetworkModel::train(std::vector<float> input, std::string expectedOutput) {
    std::vector<std::pair<std::string, float>> output = forward(input);
    std::vector<float> target(outputs.size(), 0.0f);
    float loss = 0.0f;
    for (int i = 0; i < outputs.size(); i++) {
        if (outputs[i] == expectedOutput) {
            target[i] = 1.0f;
            loss = -std::log(std::max(output[i].second, 1e-7f));
        }
    }
    std::vector<float> delta;
    for (int i = 0; i < output.size(); i++) {
        delta.push_back(output[i].second - target[i]);
    }
    for (int i = layers.size() - 1; i >= 0; i--) {
        delta = layers[i].backward(delta, learningRate);
    }
    return loss;
}

void NeuralNetworkModel::softmax(std::vector<float>& output) {
    float max = *std::max_element(output.begin(), output.end());
    std::vector<float> probabilities;
    probabilities.reserve(output.size());
    float sumExp = 0.0f;
    for (float z : output) {
        float expVal = std::exp(z - max);
        probabilities.push_back(expVal);
        sumExp += expVal;
    }
    for (float& p : probabilities) {
        p /= sumExp;
    }
    output = probabilities;
}