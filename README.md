# myShell

A simplified Unix shell written in C, built to understand process management and system calls at the OS level. It reads a command line, forks a child process, and replaces that child's memory image with the requested program using `execvp()`, while the parent waits for the child to finish before prompting again.

## Features

- Custom prompt (`GG$`) that behaves like a standard login shell
- Parses commands and arguments split on spaces/tabs (up to 50 arguments)
- Runs any external Linux command available on `$PATH` (`ls`, `cat`, `ps`, `top`, `nano`, etc.) via `fork()` + `execvp()`
- Built-in `exit` command to terminate the shell
- Handles empty input (just pressing Enter) without crashing
- Reports `command not found` for unknown commands instead of crashing the shell
- Verified correct system call behavior using `strace` (`execve`, `openat`, `mmap`, `write`, etc.)

## Build

```
make
```

This runs:

```
gcc -Wall -Wextra -c myShell.c -o myShell.o
gcc myShell.o -o myShell
```

## Run

```
./myShell
```

```
GG$ ls -la /home/user/Desktop
GG$ touch newfile.txt
GG$ cat newfile.txt
GG$ exit
```

## How it works

1. `getline()` reads a full line of input from stdin, growing its buffer automatically as needed.
2. The line is tokenized on spaces and tabs into an argument array terminated by `NULL`, the format `execvp()` expects.
3. `fork()` creates a child process.
4. The child calls `execvp(args[0], args)`, which replaces its process image with the requested program. If the command doesn't exist, the child prints an error and exits with status 127.
5. The parent calls `wait()` to block until the child finishes, then loops back to the prompt.

## Testing

Tested against standard commands (`ls`, `touch`, `cat`, `nano`, `ps`, `top`) and traced with `strace` to confirm the shell correctly issues `execve()` and lets the OS handle the rest of the system calls for each program it launches.

## Tech

C, GNU toolchain (gcc, make), Linux system calls (`fork`, `execvp`, `wait`, `getline`)
