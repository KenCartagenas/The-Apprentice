#pragma once
#include <vector>
#include <string>

class InputRegistry {
private:
    std::vector<std::vector<float>> inputs;
    std::vector<std::string> expectedOutputs;
    int lastAccessedIndex = 0;

public:
    void addInput(std::vector<float> input);
    std::vector<float> getRecentInput();
    std::string getRecentExpectedOutput() const;
    int getLastAccessedIndex() const;
    void incrementLastAccessedIndex();
    int size() const;
};