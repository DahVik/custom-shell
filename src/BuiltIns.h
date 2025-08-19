#pragma once
#include <string>
#include <vector>

class Builtins {
public:
    bool isBuiltin(const std::string& cmd);
    bool handleBuiltin(const std::vector<std::string>& args);
private:
    void handleCd(const std::vector<std::string>& args);
    void handleExit();
    void handleHistory();
    void handleJobs();
    void handleFg(const std::vector<std::string>& args);
    void handleBg(const std::vector<std::string>& args);
    std::vector<std::string> history;
};
