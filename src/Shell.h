#pragma once
#include <string>

class Shell {
public:
    void run();
private:
    void displayPrompt();
    std::string readInput();           
    void processCommand(const std::string& input);
    void loadHistory();                
    void saveHistory();               
    void loadStartupConfig();

};
