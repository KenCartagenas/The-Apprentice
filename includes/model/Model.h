#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <utility>
#include "Layer.h"

class NeuralNetworkModel {
private:
    std::vector<Layer> layers;
    float learningRate = 0.01;
    void softmax(std::vector<float>& output);
    std::vector<std::string> outputs;

public:
    NeuralNetworkModel(float learningRate, int features, std::vector<int> modelLayers, std::vector<std::string> outputs) : 
    learningRate(learningRate), outputs(outputs) {
        Layer firstLayer(modelLayers[0], features, "relu");
        layers.push_back(firstLayer);
        for (int i = 1; i < modelLayers.size(); i++) {
            Layer layer(modelLayers[i], modelLayers[i - 1], "relu");
            layers.push_back(layer);
        }
        Layer outputLayer(outputs.size(), modelLayers.back(), "softmax");
        layers.push_back(outputLayer);
    }
    std::vector<std::pair<std::string, float>> forward(std::vector<float> num);
    float train(std::vector<float> input, std::string expectedOutput);
    float trainBatch(
        const std::vector<std::vector<float>>& inputs,
        const std::vector<std::string>& expectedOutputs
    );
    void changeLearningRate(float lr);
};