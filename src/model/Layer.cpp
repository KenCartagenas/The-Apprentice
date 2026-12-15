#include "../../includes/model/Layer.h"
#include <iostream>
#include <cmath>

std::vector<float> Layer::forward(std::vector<float> num) {
    cachedInputs = num;
    preActivationScores.clear();
    postActivationScores.clear();
    preActivationScores.reserve(neurons.size());
    postActivationScores.reserve(neurons.size());

    for (int i = 0; i < neurons.size(); i++) {
        float output = 0.0f;
        for (int j = 0; j < neurons[i].getInputs(); j++) {
            output += num[j] * neurons[i].getWeight(j);
        }
        output += neurons[i].getBias();
        preActivationScores.push_back(output);

        float activatedScore = output; // Default linear / passthrough (used for softmax layer)
        if (activation == "relu") {
            activatedScore = (output > 0.0f) ? output : output*0.01;
        }
        postActivationScores.push_back(activatedScore);
    }
    return postActivationScores;
}

std::vector<float> Layer::backward(std::vector<float>& delta, float learningRate) {
    std::vector<float> deltaBehind(cachedInputs.size(), 0.0f);

    for (int i = 0; i < neurons.size(); i++) {
        float dz = delta[i];
        if (activation == "relu") {
            dz = (preActivationScores[i] > 0.0f) ? delta[i] : 0.01f*delta[i];
        }
        for (int j = 0; j < neurons[i].getInputs(); j++) {
            float oldWeight = neurons[i].getWeight(j);
            deltaBehind[j] += oldWeight * dz;

            float newWeight = oldWeight - learningRate * dz * cachedInputs[j];
            neurons[i].setWeight(j, newWeight);
        }

        // 3. Update bias
        float newBias = neurons[i].getBias() - learningRate * dz;
        neurons[i].setBias(newBias);
    }

    return deltaBehind;
}