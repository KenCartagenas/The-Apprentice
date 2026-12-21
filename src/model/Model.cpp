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
    return trainBatch({input}, {expectedOutput});
}

float NeuralNetworkModel::trainBatch(
    const std::vector<std::vector<float>>& inputs,
    const std::vector<std::string>& expectedOutputs
) {
    int batchSize = inputs.size();
    if (batchSize == 0) return 0.0f;

    for (int i = 0; i < layers.size(); i++) {
        layers[i].zeroGradients();
    }

    float totalLoss = 0.0f;

    for (int b = 0; b < batchSize; b++) {
        std::vector<std::pair<std::string, float>> output = forward(inputs[b]);
        std::vector<float> target(outputs.size(), 0.0f);

        for (int i = 0; i < outputs.size(); i++) {
            if (outputs[i] == expectedOutputs[b]) {
                target[i] = 1.0f;
                totalLoss += -std::log(std::max(output[i].second, 1e-7f));
            }
        }

        std::vector<float> delta;
        delta.reserve(output.size());
        for (int i = 0; i < output.size(); i++) {
            delta.push_back(output[i].second - target[i]);
        }

        for (int i = layers.size() - 1; i >= 0; i--) {
            delta = layers[i].backward(delta);
        }
    }

    for (int i = 0; i < layers.size(); i++) {
        layers[i].applyGradients(learningRate, batchSize);
    }

    return totalLoss / static_cast<float>(batchSize);
}

void NeuralNetworkModel::changeLearningRate(float lr) {
    learningRate = lr;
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