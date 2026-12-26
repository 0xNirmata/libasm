# libasm

English | [Français](README.fr.md)

A static library of C string and I/O functions rewritten in x86-64 assembly (NASM, Intel syntax).

## Context

This is a project from the 42 curriculum. The functions are in `srcs/`, their prototypes are in `includes/libasm.h`, and `main.c` is a test program that compares each function with its C library counterpart.

## How it works

Each function is in its own `.s` file and follows the System V calling convention: arguments arrive in `rdi`, `rsi` and `rdx`, and the result is returned in `rax`.

| Function    | What it does                                                                                  |
| ----------- | --------------------------------------------------------------------------------------------- |
| `ft_strlen` | walks the string one byte at a time and counts until the terminating zero                     |
| `ft_strcmp` | compares byte by byte and returns the difference of the first unequal bytes, read as unsigned |
| `ft_write`  | calls the Linux `write` system call                                                           |
| `ft_read`   | calls the Linux `read` system call                                                            |
| `ft_strcpy` | copies the source string into the destination, terminating zero included, and returns the destination |
| `ft_strdup` | gets the length with `ft_strlen`, allocates that length plus one with `malloc`, and copies with `ft_strcpy` |

When a system call returns a negative value, `ft_read` and `ft_write` negate it, get the address of `errno` from `__errno_location`, store the error code there and set `rax` to -1. The error code is pushed on the stack during that call, which keeps it safe and aligns the stack on 16 bytes.

`ft_strdup` keeps the source pointer on the stack across its three calls. If `malloc` fails, it returns `NULL` without copying.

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

The Makefile also has a `test` target that builds `main.c` against the library. Run the program from the root of the repository, because it reads `Makefile` to test `ft_read`:

```sh
make test
./test
```

It prints one `[ OK ]` or `[ KO ]` line per check, then a total, and exits with status 1 if a check failed. For `ft_read` and `ft_write`, each case runs the C library function and the assembly one under the same conditions and compares both the return value and `errno`.

The tests of one function can be left out with a `SKIP_` flag: `SKIP_STRLEN`, `SKIP_STRCMP`, `SKIP_STRCPY`, `SKIP_STRDUP`, `SKIP_WRITE` or `SKIP_READ`. Run `make fclean` first, because `make` does not rebuild `test` when only the flags change.

```sh
make fclean
make test SKIP="-DSKIP_WRITE -DSKIP_READ"
```

## To do

- `test_write.txt` is still tracked by git, although it is listed in `.gitignore` and the test program no longer creates it.
