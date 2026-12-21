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

        float activatedScore = output;
        if (activation == "relu") {
            activatedScore = (output > 0.0f) ? output : output * 0.01f;
        }
        postActivationScores.push_back(activatedScore);
    }
    return postActivationScores;
}

void Layer::zeroGradients() {
    weightGrads.assign(neurons.size(), std::vector<float>());
    for (int i = 0; i < neurons.size(); i++) {
        weightGrads[i].assign(neurons[i].getInputs(), 0.0f);
    }
    biasGrads.assign(neurons.size(), 0.0f);
}

std::vector<float> Layer::backward(std::vector<float>& delta) {
    std::vector<float> deltaBehind(cachedInputs.size(), 0.0f);

    for (int i = 0; i < neurons.size(); i++) {
        float dz = delta[i];
        if (activation == "relu") {
            dz = (preActivationScores[i] > 0.0f) ? delta[i] : 0.01f * delta[i];
        }
        for (int j = 0; j < neurons[i].getInputs(); j++) {
            float oldWeight = neurons[i].getWeight(j);
            deltaBehind[j] += oldWeight * dz;
            weightGrads[i][j] += dz * cachedInputs[j];
        }
        biasGrads[i] += dz;
    }

    return deltaBehind;
}

void Layer::applyGradients(float learningRate, int batchSize) {
    if (weightM.empty()) {
        weightM.assign(neurons.size(), std::vector<float>());
        weightV.assign(neurons.size(), std::vector<float>());
        for (int i = 0; i < neurons.size(); i++) {
            weightM[i].assign(neurons[i].getInputs(), 0.0f);
            weightV[i].assign(neurons[i].getInputs(), 0.0f);
        }
        biasM.assign(neurons.size(), 0.0f);
        biasV.assign(neurons.size(), 0.0f);
    }

    const float beta1 = 0.9f;
    const float beta2 = 0.999f;
    const float epsilon = 1e-8f;
    const float invBatch = 1.0f / static_cast<float>(batchSize);

    adamStep++;
    float beta1Correction = 1.0f - std::pow(beta1, adamStep);
    float beta2Correction = 1.0f - std::pow(beta2, adamStep);

    for (int i = 0; i < neurons.size(); i++) {
        for (int j = 0; j < neurons[i].getInputs(); j++) {
            float g = weightGrads[i][j] * invBatch;

            weightM[i][j] = beta1 * weightM[i][j] + (1.0f - beta1) * g;
            weightV[i][j] = beta2 * weightV[i][j] + (1.0f - beta2) * (g * g);

            float mHat = weightM[i][j] / beta1Correction;
            float vHat = weightV[i][j] / beta2Correction;

            float newWeight = neurons[i].getWeight(j) - learningRate * mHat / (std::sqrt(vHat) + epsilon);
            neurons[i].setWeight(j, newWeight);
        }

        float gb = biasGrads[i] * invBatch;

        biasM[i] = beta1 * biasM[i] + (1.0f - beta1) * gb;
        biasV[i] = beta2 * biasV[i] + (1.0f - beta2) * (gb * gb);

        float mbHat = biasM[i] / beta1Correction;
        float vbHat = biasV[i] / beta2Correction;

        float newBias = neurons[i].getBias() - learningRate * mbHat / (std::sqrt(vbHat) + epsilon);
        neurons[i].setBias(newBias);
    }

    zeroGradients();
}