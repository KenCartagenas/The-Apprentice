#pragma once
#include <vector>
#include <cmath>
#include <random>

class Neuron {
private:
    std::vector<float> weights;
    float bias;
    int inputs = 0;

public:
    Neuron(int inputs) : inputs(inputs) {
        float range = std::sqrt(2.0f/inputs);
        static std::random_device rd;
        static std::mt19937 gen(rd());
        std::uniform_real_distribution<float> dist(0-range, 0+range);
        for (int i = 0; i < inputs; i++) {
            weights.push_back(dist(gen));
        }
        bias = dist(gen);
    }
    int getInputs() { return inputs; }
    float getWeight(int inputIndex) {
        if (inputIndex >= inputs  ) return 0.0f;
        return weights[inputIndex];
    }
    void setWeight(int index, float newWeight) { weights[index] = newWeight; }
    void setBias(float newBias) { bias = newBias; }
    float getBias() { return bias; }
};