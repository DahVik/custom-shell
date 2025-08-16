#pragma once
#include <string>

class Shell {
public:
    void run();
private:
    void displayPrompt();
    std::string readInput();           // Uses readline
    void processCommand(const std::string& input);
    void loadHistory();                // new
    void saveHistory();                // new
};
