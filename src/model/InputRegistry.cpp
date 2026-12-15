#include "../../includes/model/InputRegistry.h"
#include <iostream>
#include <algorithm>
#include <iostream>
#include <numeric>
#include <random>
#include <cstdint>

void InputRegistry::addInput(std::vector<float> input, std::string expectedOutput) {
    for (size_t i = 0; i < uniqueExpectedOutputs.size(); i++) {
        if (uniqueExpectedOutputs[i] == expectedOutput) {
            if (inputLimitsPerExpectedOutputs[i] <= 0) {
                return;
            }

            if (countPerExpectedOutputs[i] >= inputLimitsPerExpectedOutputs[i]) {
                // Find the entry with the lowest timestamp (oldest) for this expectedOutput
                size_t oldestIdx = recordedExpectedOutputs.size();
                uint64_t minTime = UINT64_MAX;

                for (size_t j = 0; j < recordedExpectedOutputs.size(); j++) {
                    if (recordedExpectedOutputs[j] == expectedOutput && timestamps[j] < minTime) {
                        minTime = timestamps[j];
                        oldestIdx = j;
                    }
                }

                if (oldestIdx < recordedExpectedOutputs.size()) {
                    inputs[oldestIdx] = std::move(input);
                    recordedExpectedOutputs[oldestIdx] = std::move(expectedOutput);
                    timestamps[oldestIdx] = nextTimestamp++;
                    return;
                }
            }

            inputs.push_back(std::move(input));
            recordedExpectedOutputs.push_back(std::move(expectedOutput));
            timestamps.push_back(nextTimestamp++);
            countPerExpectedOutputs[i]++;
            return;
        }
    }
}

std::vector<float> InputRegistry::getRecentInput() {
    if (inputs.empty() || lastAccessedIndex < 0 || static_cast<size_t>(lastAccessedIndex) >= inputs.size()) {
        return {};
    }
    return inputs[lastAccessedIndex];
}

int InputRegistry::getLastAccessedIndex() const {
    return lastAccessedIndex;
}

std::string InputRegistry::getRecentExpectedOutput() {
    if (recordedExpectedOutputs.empty() || lastAccessedIndex < 0 || static_cast<size_t>(lastAccessedIndex) >= recordedExpectedOutputs.size()) {
        return "";
    }
    return recordedExpectedOutputs[lastAccessedIndex];
}

void InputRegistry::incrementLastAccessedIndex() {
    lastAccessedIndex++; // Let it reach inputs.size() so getters return empty and signal the end
}

void InputRegistry::resetLastAccessedIndex() {
    for (size_t i = 0; i < uniqueExpectedOutputs.size(); i++) {
        std::cout << uniqueExpectedOutputs[i] << ": " << countPerExpectedOutputs[i] << '\n';
    }
    lastAccessedIndex = 0;
}

int InputRegistry::size() const {
    return inputs.size();
}

void InputRegistry::shuffle() {
    if (inputs.size() <= 1) {
        lastAccessedIndex = 0;
        return;
    }

    std::vector<size_t> indices(inputs.size());
    std::iota(indices.begin(), indices.end(), 0);

    static std::mt19937 rng(std::random_device{}());
    std::shuffle(indices.begin(), indices.end(), rng);

    std::vector<std::vector<float>> shuffledInputs;
    std::vector<std::string> shuffledOutputs;
    std::vector<uint64_t> shuffledTimestamps;
    shuffledInputs.reserve(inputs.size());
    shuffledOutputs.reserve(recordedExpectedOutputs.size());
    shuffledTimestamps.reserve(timestamps.size());

    for (size_t idx : indices) {
        shuffledInputs.push_back(std::move(inputs[idx]));
        shuffledOutputs.push_back(std::move(recordedExpectedOutputs[idx]));
        shuffledTimestamps.push_back(timestamps[idx]);
    }

    inputs = std::move(shuffledInputs);
    recordedExpectedOutputs = std::move(shuffledOutputs);
    timestamps = std::move(shuffledTimestamps);
    lastAccessedIndex = 0;
}