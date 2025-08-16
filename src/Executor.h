#pragma once
#include <string>
#include <vector>
#include <string>

class Executor {
public:
    void execute(const std::string& input);
private:
    void executePiped(std::vector<std::string>& commands);
};
