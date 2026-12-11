#include <iostream>
#include <vector>
#include "Model.h"

int main() {
    
    std::vector<int> layers = {32, 64, 32};
    std::vector<std::string> outputs = {"run", "fight", "heal", "idle"};
    Model model(4, layers, outputs);
    std::vector<float> inputs = {0.6f, 1.0f, 0.3f, 0.03};
    std::vector<std::pair<std::string, float>> results = model.forward(inputs);
    for (const auto& result : results) {
        std::cout << result.first << ": " << result.second << std::endl;
    }
    return 0;
}