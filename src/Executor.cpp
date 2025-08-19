#include "Executor.h"
#include "Builtins.h"
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h> // open()
#include <vector>
#include <iostream>
#include <sstream>
#include <algorithm>

std::vector<Job> Executor::jobs;
static int jobCounter = 1;

void Executor::markJobAsDone(pid_t pid) {
    for (auto& job : jobs) {
        if (job.pid == pid) {
            job.running = false;
            break;
        }
    }

    // Optionally: remove finished jobs from list
    jobs.erase(
        std::remove_if(jobs.begin(), jobs.end(), [](const Job& job) {
            return !job.running;
        }),
        jobs.end()
    );
}


std::vector<std::string> split(const std::string &input, char delimiter = ' ')
{
    std::istringstream iss(input);
    std::vector<std::string> tokens;
    std::string token;
    while (std::getline(iss, token, delimiter))
    {
        if (!token.empty())
            tokens.push_back(token);
    }
    return tokens;
}

void Executor::execute(const std::string &input)
{
    if (input.find('|') != std::string::npos)
    {
        std::vector<std::string> commands = split(input, '|');
        for (auto &cmd : commands)
        {
            while (!cmd.empty() && cmd.front() == ' ')
                cmd.erase(cmd.begin());
            while (!cmd.empty() && cmd.back() == ' ')
                cmd.pop_back();
        }
        executePiped(commands);
        return;
    }

    bool background = false;
    std::vector<std::string> args = split(input);
    if (args.empty())
        return;

    // Detect &
    if (args.back() == "&")
    {
        background = true;
        args.pop_back(); // Remove & from args
    }

    static Builtins builtins;
    if (builtins.isBuiltin(args[0]))
    {
        builtins.handleBuiltin(args);
        return;
    }

    std::vector<char *> cargs;
    for (auto &arg : args)
        cargs.push_back(&arg[0]);
    cargs.push_back(nullptr);

    pid_t pid = fork();
    if (pid == 0)
    {
        // Check for redirection
        int inFd = -1, outFd = -1;
        std::vector<std::string> args_clean;
        for (size_t i = 0; i < args.size(); ++i)
        {
            if (args[i] == "<" && i + 1 < args.size())
            {
                inFd = open(args[i + 1].c_str(), O_RDONLY);
                if (inFd < 0)
                {
                    perror("input file");
                    exit(1);
                }
                ++i; // skip filename
            }
            else if (args[i] == ">" && i + 1 < args.size())
            {
                outFd = open(args[i + 1].c_str(), O_CREAT | O_WRONLY | O_TRUNC, 0644);
                if (outFd < 0)
                {
                    perror("output file");
                    exit(1);
                }
                ++i; // skip filename
            }
            else
            {
                args_clean.push_back(args[i]);
            }
        }

        // Redirect stdin if needed
        if (inFd != -1)
        {
            dup2(inFd, STDIN_FILENO);
            close(inFd);
        }

        // Redirect stdout if needed
        if (outFd != -1)
        {
            dup2(outFd, STDOUT_FILENO);
            close(outFd);
        }

        // Prepare execvp args
        std::vector<char *> cargs;
        for (auto &arg : args_clean)
            cargs.push_back(&arg[0]);
        cargs.push_back(nullptr);

        execvp(cargs[0], cargs.data());
        perror("exec failed");
        exit(EXIT_FAILURE);
    }

    else if (pid > 0)
    {
        if (background)
        {
            jobs.push_back({jobCounter++, pid, input, true});
            std::cout << "[Job " << jobCounter - 1 << "] " << pid << " running in background\n";
        }
        else
        {
            waitpid(pid, nullptr, 0);
        }
    }
    else
    {
        perror("fork failed");
    }
}

void Executor::executePiped(std::vector<std::string> &commands)
{
    int num = commands.size();
    int pipefd[2];
    int prev_read = -1;

    for (int i = 0; i < num; ++i)
    {
        pipe(pipefd);

        pid_t pid = fork();
        if (pid == 0)
        {
            // If not first command, set stdin to previous pipe read
            if (prev_read != -1)
            {
                dup2(prev_read, STDIN_FILENO);
                close(prev_read);
            }

            // If not last command, set stdout to pipe write
            if (i < num - 1)
            {
                dup2(pipefd[1], STDOUT_FILENO);
            }

            close(pipefd[0]); // Close unused read end

            std::vector<std::string> args = split(commands[i]);
            std::vector<char *> cargs;
            for (auto &arg : args)
                cargs.push_back(&arg[0]);
            cargs.push_back(nullptr);

            execvp(cargs[0], cargs.data());
            perror("exec failed");
            exit(EXIT_FAILURE);
        }
        else if (pid > 0)
        {
            waitpid(pid, nullptr, 0);
            close(pipefd[1]); // Parent closes write end
            if (prev_read != -1)
                close(prev_read);
            prev_read = pipefd[0]; // Save read end for next command
        }
        else
        {
            perror("fork failed");
        }
    }
}
