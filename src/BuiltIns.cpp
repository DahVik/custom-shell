#include "Builtins.h"
#include "Executor.h"
#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

bool Builtins::isBuiltin(const std::string& cmd) {
    return (cmd == "cd" || cmd == "exit" || cmd == "history" ||
            cmd == "jobs" || cmd == "fg" || cmd == "bg");
}

bool Builtins::handleBuiltin(const std::vector<std::string>& args) {
    if (args.empty()) return false;

    std::string cmd = args[0];
    history.push_back(cmd);

    if (cmd == "cd") {
        handleCd(args);
        return true;
    } else if (cmd == "exit") {
        handleExit();
        return true;
    } else if (cmd == "history") {
        handleHistory();
        return true;
    } else if (cmd == "jobs") {
        handleJobs();
        return true;
    } else if (cmd == "fg") {
        handleFg(args);
        return true;
    } else if (cmd == "bg") {
        handleBg(args);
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

void Builtins::handleJobs() {
    for (const auto& job : Executor::jobs) {
        std::cout << "[" << job.id << "] " << job.pid << " "
                  << (job.running ? "Running" : "Stopped") << "  "
                  << job.command << "\n";
    }
}

void Builtins::handleFg(const std::vector<std::string>& args) {
    if (args.size() < 2 || args[1][0] != '%') {
        std::cerr << "Usage: fg %<job_id>\n";
        return;
    }

    int jobId = std::stoi(args[1].substr(1));
    for (auto& job : Executor::jobs) {
        if (job.id == jobId) {
            job.running = true;
            kill(job.pid, SIGCONT);
            waitpid(job.pid, nullptr, 0);
            return;
        }
    }
    std::cerr << "fg: job not found\n";
}

void Builtins::handleBg(const std::vector<std::string>& args) {
    if (args.size() < 2 || args[1][0] != '%') {
        std::cerr << "Usage: bg %<job_id>\n";
        return;
    }

    int jobId = std::stoi(args[1].substr(1));
    for (auto& job : Executor::jobs) {
        if (job.id == jobId) {
            job.running = true;
            kill(job.pid, SIGCONT);
            std::cout << "Resumed job [" << job.id << "] in background\n";
            return;
        }
    }
    std::cerr << "bg: job not found\n";
}
