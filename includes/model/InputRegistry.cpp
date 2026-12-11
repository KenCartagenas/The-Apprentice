#include "InputRegistry.h"

void InputRegistry::addInput(std::vector<float> input) {
    inputs.push_back(input);
}

std::vector<float> InputRegistry::getRecentInput() {
    return inputs[lastAccessedIndex];
}

int InputRegistry::getLastAccessedIndex() const {
    return lastAccessedIndex;
}

std::string InputRegistry::getRecentExpectedOutput() const {
    return expectedOutputs[lastAccessedIndex];
}

void InputRegistry::incrementLastAccessedIndex() {
    if (lastAccessedIndex < inputs.size() - 1) lastAccessedIndex++;
}

int InputRegistry::size() const {
    return inputs.size();
}
