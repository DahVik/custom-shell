# 🐚 Custom Operating System Shell (C++)

A fully functional Unix-style shell built from scratch in C++, designed to demonstrate deep understanding of Operating Systems, Process Management, File I/O, and Object-Oriented Programming.

---

## 🚀 Features

✅ **Core Shell Capabilities**
- Command execution (e.g., `ls`, `echo`, `pwd`)
- Built-in commands: `cd`, `exit`, `history`, `jobs`, `fg`, `bg`
- Command history with up/down arrow key navigation
- Startup configuration via `.myshellrc`

✅ **Advanced Shell Features**
- I/O Redirection: `>`, `<`
- Piping: `ls | grep txt`
- Background execution: `sleep 10 &`
- Job control: `jobs`, `fg %1`, `bg %1`
- Signal handling: `Ctrl+C` (SIGINT), `SIGCHLD` cleanup
- Tab-completion for commands and files (in progress)

✅ **Architecture**
- Modular OOP design (Shell, Executor, Builtins, History)
- Clean and extendable codebase using modern C++

---
