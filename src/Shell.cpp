#include "Shell.h"
#include "Executor.h"
#include <iostream>
#include <readline/readline.h>
#include <readline/history.h>
#include <cstdlib>
#include <fstream>
#include <dirent.h>
#include <cstring>
#include <cstdlib>
#include <sys/stat.h>
#include <sstream>


char* commandGenerator(const char* text, int state) {
    static std::vector<std::string> matches;
    static size_t match_index;

    if (state == 0) {
        matches.clear();
        match_index = 0;

        std::string text_str(text);
        std::string dir_path = ".";
        std::string prefix = text_str;

        // If text includes a slash, extract directory and prefix
        size_t slash_pos = text_str.rfind('/');
        if (slash_pos != std::string::npos) {
            dir_path = text_str.substr(0, slash_pos);
            prefix = text_str.substr(slash_pos + 1);
        }

        DIR* dp = opendir(dir_path.c_str());
        if (dp) {
            struct dirent* entry;
            while ((entry = readdir(dp)) != nullptr) {
                std::string name = entry->d_name;
                if (name.rfind(prefix, 0) == 0) { // starts with prefix
                    std::string full = (dir_path == "." ? "" : dir_path + "/") + name;
                    matches.push_back(full);
                }
            }
            closedir(dp);
        }

        // If no slash: also try searching system commands
        if (slash_pos == std::string::npos) {
            const char* path_env = getenv("PATH");
            if (path_env) {
                std::istringstream paths(path_env);
                std::string dir;
                while (std::getline(paths, dir, ':')) {
                    DIR* dp2 = opendir(dir.c_str());
                    if (dp2) {
                        struct dirent* entry;
                        while ((entry = readdir(dp2)) != nullptr) {
                            std::string name = entry->d_name;
                            if (name.rfind(prefix, 0) == 0) {
                                matches.push_back(name);
                            }
                        }
                        closedir(dp2);
                    }
                }
            }
        }
    }

    if (match_index < matches.size()) {
        return strdup(matches[match_index++].c_str());
    } else {
        return nullptr;
    }
}



char** commandCompleter(const char* text, int start, int end) {
    rl_attempted_completion_over = 1;
    return rl_completion_matches(text, commandGenerator);
}


const std::string HISTORY_FILE = ".myshell_history";

void Shell::run() {
    loadHistory();
    loadStartupConfig();
    rl_attempted_completion_function = commandCompleter;
    while (true) {
        displayPrompt();
        std::string input = readInput();
        if (input.empty()) continue;
        add_history(input.c_str());
        processCommand(input);
    }
    saveHistory();
}

void Shell::loadStartupConfig() {
    const char* home = getenv("HOME");
    if (!home) return;

    std::string rcPath = std::string(home) + "/.myshellrc";
    std::ifstream file(rcPath);
    if (!file.is_open()) return;

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        processCommand(line);
    }

    file.close();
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
