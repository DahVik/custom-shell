#include "src/Shell.h"
#include <signal.h>
#include <sys/wait.h>
#include <unistd.h>
#include <iostream>
#include "src/Executor.h"


// Clean up background children to avoid zombies
void sigchld_handler(int sig) {
    (void)sig;
    int status;
    pid_t pid;
    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        Executor::markJobAsDone(pid);
    }
}


// Block Ctrl+C from killing the shell itself
void sigint_handler(int sig) {
    std::cout << "\nUse 'exit' to quit the shell\nmyshell> ";
    std::cout.flush();
}

int main() {
    signal(SIGCHLD, sigchld_handler);
    signal(SIGINT, sigint_handler);  // ignore Ctrl+C in shell

    Shell shell;
    shell.run();
    return 0;
}

