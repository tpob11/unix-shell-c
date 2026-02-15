# Unix Shell Implementation (C)

A minimal Unix-style shell written in C.  
Built to demonstrate process control, system calls, and low-level program execution in a Unix environment.
**This is a school lab/project**

## Features

- Command parsing from user input
- Process creation using `fork()`
- Program execution via `execvp()`
- Foreground process handling with `waitpid()`
- Basic error handling for invalid commands
- Clean separation between parent and child process logic

## Concepts Practiced

- Process control and lifecycle
- System calls (`fork`, `exec`, `waitpid`)
- Input parsing
- Memory management fundamentals
- Error handling and debugging
- Foreground vs background execution

## Example Usage

```bash
$ ./mushb
mushb> ls
mushb> sleep 3
mushb> invalidCommand
exec error: No such file or directory
