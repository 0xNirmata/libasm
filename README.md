# libasm

English | [Français](README.fr.md)

A static library of C string and I/O functions rewritten in x86-64 assembly (NASM, Intel syntax).

## Context

This is a project from the 42 curriculum. The functions are in `srcs/`, the prototypes of `ft_strlen`, `ft_strcmp`, `ft_write` and `ft_read` are in `includes/libasm.h`, and `main.c` is a test program that compares results with expected values or with the C library.

## How it works

Each function is in its own `.asm` file and follows the System V calling convention: arguments arrive in `rdi`, `rsi` and `rdx`, and the result is returned in `rax`.

| Function    | What it does today                                                                            |
| ----------- | --------------------------------------------------------------------------------------------- |
| `ft_strlen` | walks the string one byte at a time and counts until the terminating zero                     |
| `ft_strcmp` | compares byte by byte and returns the difference of the first unequal bytes, read as unsigned |
| `ft_write`  | calls the Linux `write` system call                                                           |
| `ft_read`   | calls the Linux `read` system call                                                            |
| `ft_strcpy` | is a stub: it returns without copying anything                                                |

When a system call returns a negative value, `ft_read` and `ft_write` negate it, get the address of `errno` from `__errno_location`, store the error code there and set `rax` to -1. In `ft_write`, this error branch has no `ret` instruction after that step.

## Dependencies

- Linux on x86-64
- `nasm`
- `gcc`
- `make`
- `ar`

## Build and usage

```sh
make
```

This assembles the sources into `objs/` and archives them into `libasm.a`. `make clean` removes the object files, `make fclean` also removes the library and the test program, and `make re` rebuilds the library from scratch.

To use the library, include `libasm.h` and link with `libasm.a`. Save this as `demo.c` at the root of the repository:

```c
#include "libasm.h"

int main(void)
{
    const char *msg = "hello\n";

    ft_write(1, msg, ft_strlen(msg));
    return (ft_strcmp(msg, "hello\n"));
}
```

This program prints `hello` using `ft_strlen` for the length, and exits with status 0 because the two strings are equal.

```sh
gcc -Wall -Wextra -Werror -Iincludes demo.c -L. -lasm -o demo
./demo
```

The Makefile also has a `test` target that builds `main.c` against the library. It does not compile at present: `main.c` calls `ft_strcpy` and `ft_strdup`, which `libasm.h` does not declare. `ft_strdup` has no source file either.

```sh
make test
```

## To do

- `srcs/ft_strcpy.asm`: the body is empty. `ft_strdup` has no source file. Their prototypes are commented out in `includes/libasm.h:19-20`.
- `srcs/ft_write.asm:17`: the error branch has no `ret`.
- `srcs/ft_strlen.asm:6`: `call .loop` should be a jump; `ret` currently runs twice.
- `srcs/ft_read.asm:15-17`, `srcs/ft_write.asm:14-16`: the error code is kept in `rdi` across the `call` to `__errno_location`, which may overwrite it, and the stack is not aligned on 16 bytes before that call.
