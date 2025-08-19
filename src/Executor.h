#pragma once
#include <string>
#include <vector>
#include <string>

struct Job {
    int id;
    pid_t pid;
    std::string command;
    bool running;
};

class Executor {
public:
    void execute(const std::string& input);
    static void markJobAsDone(pid_t pid);
    static std::vector<Job> jobs;
private:
    void executePiped(std::vector<std::string>& commands);
};
