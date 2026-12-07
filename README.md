_This project has been created as part of the 42 curriculum by pprates._

# get_next_line

## Description

**get_next_line** is a project from the 42 curriculum that consists of implementing a function capable of reading a file descriptor one line at a time.

The main goal is to understand file descriptors, the `read()` system call, static variables, dynamic memory allocation, and buffer management in C.

Unlike traditional reading operations, `get_next_line()` returns only one line per function call, preserving the remaining content for subsequent calls.

The function must:

- Read from a file descriptor.
- Return one line at a time, including the newline character (`\n`) when present.
- Handle lines of different lengths.
- Work with different `BUFFER_SIZE` values.
- Preserve unread content between function calls.
- Return `NULL` when there is nothing more to read or when an error occurs.
- Manage dynamically allocated memory correctly.

### Function Prototype

```c
char *get_next_line(int fd);
```

### Return Values

| Return   | Description                                                             |
| -------- | ----------------------------------------------------------------------- |
| A string | The next line read from the file descriptor, including `\n` if present. |
| `NULL`   | End of file with no remaining content, or an error.                     |

## Instructions

### Requirements

- A C compiler (e.g., `cc`).
- Standard C library.
- A Unix-based operating system.

### Compilation

Create the test `main.c` shown below, then compile it with the project sources:

```bash
cc -Wall -Wextra -Werror \
get_next_line.c get_next_line_utils.c main.c -o get_next_line
```

`BUFFER_SIZE` determines the maximum number of bytes read in each call to `read()`.

The current header defines it directly as `42`:

```c
#define BUFFER_SIZE 42
```

To try another value with the current code, edit this definition in `get_next_line.h`.

For example:

- `BUFFER_SIZE=1`: reads one byte at a time.
- `BUFFER_SIZE=42`: reads up to 42 bytes at a time.
- `BUFFER_SIZE=1024`: reads up to 1024 bytes at a time.

Defining `BUFFER_SIZE` with `-D` while the header defines it unconditionally can cause a macro redefinition diagnostic. To support compiler overrides, the header definition would first need an `#ifndef BUFFER_SIZE` guard.

### Execution

Run the compiled program:

```bash
./get_next_line
```

Create an `example.txt` file to read and use this test `main.c`:

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void)
{
    int     fd;
    char    *line;

    fd = open("example.txt", O_RDONLY);
    if (fd < 0)
        return (1);

    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }

    close(fd);
    return (0);
}
```

The `main.c` file is only for testing and does not need to be submitted as part of the mandatory project.

## How It Works

### 1. Static Buffer

The implementation uses a static character array:

```c
static char buffer[BUFFER_SIZE + 1];
```

A static variable retains its value between function calls.

This is important because `read()` can retrieve more than one line at a time. Instead of losing the remaining content when the function returns, the static buffer preserves it for the next call.

The buffer has `BUFFER_SIZE + 1` positions to accommodate the characters read and the null terminator (`\0`).

### 2. Reading Content

The `read()` system call retrieves data from the file descriptor:

```c
read_bytes = read(fd, buffer, BUFFER_SIZE);
```

It returns:

- A positive value: the number of bytes successfully read.
- `0`: end of file (EOF).
- `-1`: an error occurred.

The number of bytes returned determines where the null terminator must be placed:

```c
buffer[read_bytes] = '\0';
```

This allows the buffer to be treated as a string.

### 3. Accumulating the Line

The implementation uses a dynamically allocated string called `line` to accumulate the content retrieved from the buffer.

Each new chunk is appended to the previously accumulated content using `ft_strjoin()`. This helper copies the new chunk only up to and including its first `\n`, or to its end if no newline is present. After a successful allocation and copy, it frees the previous accumulated string.

This is necessary because a complete line may be larger than `BUFFER_SIZE`.

For example, with `BUFFER_SIZE=5`:

```text
File content: Hello World\n

First read:   Hello
Second read:   Worl
Third read:  d\n
```

The accumulated string eventually becomes:

```text
Hello World\n
```

### 4. Finding the Newline

The loop condition `while (!has_newline(line))` checks the accumulated line before reading another chunk. `has_newline()` returns `1` when a newline is present and `0` otherwise, including when `line` is `NULL`.

If a newline is found, the function has enough content to return a complete line.

If no newline is found, the function continues reading and accumulating content.

### 5. Preserving Remaining Content

When a newline is found, `trim_buffer()` updates the static buffer.

It removes the content up to and including the first newline character, shifting the remaining characters to the beginning of the buffer.

For example:

Before:

```text
Hello\nWorld\n
```

After extracting the first line:

```text
World\n
```

The remaining content is preserved for the next function call.

### 6. Handling End of File

When `read()` returns `0`, the function has reached EOF.

There are two possible situations:

- If accumulated content remains, it should be returned as the final line, even if it does not end with `\n`.
- If no content remains, the function returns `NULL`.

## Algorithm

### Selected Approach: Static Buffer and Dynamic String Accumulation

The algorithm combines a static buffer with dynamic memory allocation to read and return one line at a time.

The static buffer stores unread content between function calls, while the dynamically allocated `line` accumulates the content retrieved through successive `read()` operations.

The algorithm follows these steps:

1. **Validate the input:** Return `NULL` if `fd < 0` or `BUFFER_SIZE <= 0`. Other descriptor errors are detected when `read()` is called.
2. **Check the static buffer:** If unread content exists, append it to the line being constructed.
3. **Search for a newline:** Use `has_newline()` to check whether a complete line is available.
4. **Read more content:** If no newline is found, call `read()` to retrieve another chunk.
5. **Append the content:** Use `ft_strjoin()` to append the new chunk up to and including its first newline, freeing the previous line after a successful allocation.
6. **Repeat:** Continue reading until a newline is found or EOF is reached.
7. **Update the buffer:** Use `trim_buffer()` to preserve the content after the first newline, or clear the buffer if there is no newline.
8. **Return the line:** Return the accumulated string, including a final line without a newline. At EOF with no accumulated content, return `NULL`.
9. **Handle read errors:** Clear the buffer, free the accumulated line, and return `NULL` if `read()` returns `-1`.

### Why This Algorithm?

This approach was selected because it allows the function to handle lines of arbitrary length without depending on a fixed line size.

The static buffer avoids unnecessary data loss between function calls, while dynamic allocation allows the accumulated line to grow as needed.

Reading content in chunks also reduces the number of system calls compared to reading one character at a time.

The separation between reading, string manipulation, newline detection, and buffer management makes the implementation easier to understand and maintain.

## Functions Description

### Main Function

#### `get_next_line(int fd)`

```c
char *get_next_line(int fd);
```

The main function responsible for reading and returning one line from a file descriptor.

It uses a static buffer to preserve unread content and a dynamically allocated string to accumulate the data retrieved through `read()`.

It coordinates the reading process, newline detection, and buffer management.

Returns the next line as a dynamically allocated string, or `NULL` when there is no more content or an error occurs.

### Utility Functions

#### `ft_strlen(const char *s)`

```c
size_t ft_strlen(const char *s);
```

Calculates and returns the length of a string, excluding the null terminator (`\0`).

It iterates through the string until it reaches the null terminator. If `s` is `NULL`, it returns `0`.

Used to determine string lengths before allocating memory or copying content.

#### `ft_strjoin(char *s1, char *s2)`

```c
char *ft_strjoin(char *s1, char *s2);
```

Builds a new accumulated line from `s1` and a chunk in `s2`.

- Allocates `ft_strlen(s1) + ft_strlen(s2) + 1` bytes.
- Copies all of `s1`, which may be `NULL` when starting a line.
- Copies `s2` up to and including its first `\n`, or to its end.
- Adds the null terminator and frees `s1` after a successful copy.
- Returns the new string, or `NULL` if allocation fails.

`s2` must be a valid null-terminated string. The function does not modify or free it, so any content after its first newline remains in the static buffer for `trim_buffer()` to preserve.

On allocation failure, `s1` is not freed. The caller currently overwrites its pointer without checking this failure; see the limitations below.

#### `has_newline(char *s)`

```c
ssize_t has_newline(char *s);
```

Checks whether a string contains a newline (`\n`). Despite the `ssize_t` return type, its result is a flag:

- `1` if a newline is found.
- `0` if no newline is found or `s` is `NULL`.

Used by `get_next_line()` to decide whether to continue reading.

#### `trim_buffer(char *s)`

```c
void trim_buffer(char *s);
```

Updates the buffer after a line has been extracted.

It searches for the first newline character, moves past it, and shifts all remaining characters to the beginning of the string.

This ensures that unread content is preserved for the next function call.

## Memory Management

Memory management is an important aspect of this project because it relies on dynamic allocation.

The static buffer has static storage duration and does not need to be freed. The accumulated line is dynamically allocated.

After a successful join, `ft_strjoin()` frees the old accumulated line. When `read()` fails, `get_next_line()` frees the current line and clears the static buffer.

Allocation failures are not fully handled by the current implementation: if `ft_strjoin()` fails, assigning its result directly to `line` can lose the previous allocation and accumulated content.

The caller is responsible for freeing the string returned by `get_next_line()`.

Example:

```c
char *line;

line = get_next_line(fd);
if (line)
{
    printf("%s", line);
    free(line);
}
```

### Expected Behavior

The following cases describe the intended behavior; this table is not a test report:

| Case                           | Expected behavior                                         |
| ------------------------------ | --------------------------------------------------------- |
| Empty file                     | Return `NULL`.                                            |
| File containing one line       | Return the line, then `NULL`.                             |
| Line ending with `\n`          | Include `\n` in the returned string.                      |
| Last line without `\n`         | Return the remaining content.                             |
| Multiple consecutive newlines  | Return each newline as an individual line.                |
| Very long line                 | Continue reading until a newline or EOF is reached.       |
| `BUFFER_SIZE=1`                | Read one byte at a time.                                  |
| Invalid file descriptor        | Return `NULL`.                                            |
| `read()` error                 | Return `NULL` and release allocated memory.               |
| Different `BUFFER_SIZE` values | Maintain the expected behavior regardless of buffer size. |

## Bonus

The bonus implementation extends the mandatory part by supporting multiple file descriptors simultaneously.

### Multiple File Descriptors

Instead of using a single static buffer, the implementation uses a two-dimensional array:

```c
static char buffer[FOPEN_MAX][BUFFER_SIZE + 1];

Each file descriptor has its own independent buffer, identified by its FD index.

This allows the function to switch between different file descriptors without losing previously unread content.
How It Works
1. Validate the file descriptor: Check whether the FD is within the supported range.
2. Access its buffer: Use buffer[fd] to retrieve the content previously stored for that file descriptor.
3. Read independently: New content is read into the corresponding buffer without affecting other file descriptors.
4. Preserve remaining content: After extracting a line, trim_buffer() keeps the unread content for the next call.
Key Features
- Supports multiple file descriptors simultaneously.
- Maintains an independent static buffer for each FD.
- Preserves unread content when switching between file descriptors.
- Prevents content from different files from interfering with each other.
- Maintains the same line-reading behavior as the mandatory implementation.
```
## Resources

### Documentation

- [read() — Linux Manual](https://man7.org/linux/man-pages/man2/read.2.html)
- [open() — Linux Manual](https://man7.org/linux/man-pages/man2/open.2.html)
- [close() — Linux Manual](https://man7.org/linux/man-pages/man2/close.2.html)
- [malloc() — Linux Manual](https://man7.org/linux/man-pages/man3/malloc.3.html)
- [free() — Linux Manual](https://man7.org/linux/man-pages/man3/free.3.html)
- [Static Variables in C](https://en.cppreference.com/w/c/language/static_storage_duration.html)

### Learning Resources

- [42 get_next_line Subject](https://cdn.intra.42.fr/pdf/pdf/118009/en.subject.pdf)
- [GNU C Reference Manual](https://www.gnu.org/software/gnu-c-manual/gnu-c-manual.html)

### AI Usage

AI tools were used as learning and development support throughout the project.

They were used for:

- Understanding project requirements and expected function behavior.
- Clarifying C concepts such as static variables, file descriptors, dynamic memory allocation, and buffer management.
- Understanding the `read()` system call and incremental reading.
- Discussing algorithmic approaches and their trade-offs.
- Identifying potential edge cases and understanding memory management.
- Supporting the organization and documentation of the project.

AI was used as a learning resource to support understanding and problem-solving rather than as a replacement for independent implementation and technical decisions.
