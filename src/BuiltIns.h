#pragma once
#include <string>
#include <vector>

class Builtins {
public:
    bool handleBuiltin(const std::vector<std::string>& args);
    bool isBuiltin(const std::string& cmd);
private:
    void handleCd(const std::vector<std::string>& args);
    void handleExit();
    void handleHistory();
    std::vector<std::string> history;
};
