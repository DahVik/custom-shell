#include "Shell.h"
#include "Executor.h"
#include <iostream>
#include <readline/readline.h>
#include <readline/history.h>
#include <cstdlib>
#include <fstream>

const std::string HISTORY_FILE = ".myshell_history";

void Shell::run() {
    loadHistory();
    while (true) {
        displayPrompt();
        std::string input = readInput();
        if (input.empty()) continue;
        add_history(input.c_str());
        processCommand(input);
    }
    saveHistory();
}

void Shell::displayPrompt() {
    // nothing needed - prompt is handled inside readline()
}

std::string Shell::readInput() {
    char* input = readline("myshell> ");
    if (!input) return ""; // Ctrl+D
    std::string command(input);
    free(input);
    return command;
}

void Shell::processCommand(const std::string& input) {
    Executor executor;
    executor.execute(input);
}

void Shell::loadHistory() {
    using_history();
    std::ifstream infile(HISTORY_FILE);
    std::string line;
    while (std::getline(infile, line)) {
        if (!line.empty()) add_history(line.c_str());
    }
}

void Shell::saveHistory() {
    write_history(HISTORY_FILE.c_str());
}
