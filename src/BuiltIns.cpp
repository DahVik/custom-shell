#include "Builtins.h"
#include <iostream>
#include <unistd.h>

bool Builtins::isBuiltin(const std::string& cmd) {
    return (cmd == "cd" || cmd == "exit" || cmd == "history");
}

bool Builtins::handleBuiltin(const std::vector<std::string>& args) {
    if (args.empty()) return false;

    std::string cmd = args[0];
    history.push_back(cmd);  // Track commands

    if (cmd == "cd") {
        handleCd(args);
        return true;
    } else if (cmd == "exit") {
        handleExit();
        return true;
    } else if (cmd == "history") {
        handleHistory();
        return true;
    }

    return false;
}

void Builtins::handleCd(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        std::cerr << "cd: missing argument\n";
        return;
    }
    if (chdir(args[1].c_str()) != 0) {
        perror("cd");
    }
}

void Builtins::handleExit() {
    std::cout << "Exiting myshell...\n";
    exit(0);
}

void Builtins::handleHistory() {
    std::cout << "Command History:\n";
    for (const auto& cmd : history) {
        std::cout << cmd << "\n";
    }
}
