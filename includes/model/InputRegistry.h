#pragma once
#include <vector>
#include <string>
#include <cstdint>

class InputRegistry {
private:
    std::vector<std::vector<float>> inputs;
    std::vector<std::string> recordedExpectedOutputs;
    std::vector<uint64_t> timestamps;
    uint64_t nextTimestamp = 0;

    std::vector<std::string> uniqueExpectedOutputs;
    std::vector<int> countPerExpectedOutputs;
    std::vector<int> inputLimitsPerExpectedOutputs;
    int lastAccessedIndex = 0;

public:
    InputRegistry(std::vector<std::string> expectedOutputs, std::vector<int> inputLimitsPerExpectedOutputs)
        : uniqueExpectedOutputs(expectedOutputs),
          inputLimitsPerExpectedOutputs(inputLimitsPerExpectedOutputs) {
        countPerExpectedOutputs.assign(uniqueExpectedOutputs.size(), 0);
    }
    void addInput(std::vector<float> input, std::string expectedOutput);
    std::vector<float> getRecentInput();
    std::string getRecentExpectedOutput();
    int getLastAccessedIndex() const;
    void incrementLastAccessedIndex();
    void resetLastAccessedIndex();
    int size() const;
    void shuffle();
};