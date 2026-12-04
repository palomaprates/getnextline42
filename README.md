*This project has been created as part of the 42 curriculum by pprates.*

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

| Return | Description |
|---|---|
| A string | The next line read from the file descriptor, including `\n` if present. |
| `NULL` | End of file with no remaining content, or an error. |

## Instructions

### Requirements

- A C compiler (e.g., `cc`).
- Standard C library.
- A Unix-based operating system.

### Compilation

Compile the project using:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
get_next_line.c get_next_line_utils.c main.c -o get_next_line
```

`BUFFER_SIZE` determines the maximum number of bytes read in each call to `read()`.

For example:
- `BUFFER_SIZE=1`: reads one byte at a time.
- `BUFFER_SIZE=42`: reads up to 42 bytes at a time.
- `BUFFER_SIZE=1024`: reads up to 1024 bytes at a time.

The value can be changed during compilation without modifying the source code.

### Execution

Run the compiled program:

```bash
./get_next_line
```

A simple `main.c` can be used to test the function:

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

Each new chunk is concatenated with the previously accumulated content using `ft_strjoin()`.

This is necessary because a complete line may be larger than `BUFFER_SIZE`.

For example, with `BUFFER_SIZE=5`:

```text
File content: Hello World\n

First read:   Hello
Second read:  Worl
Third read:   d\n
```

The accumulated string eventually becomes:

```text
Hello World\n
```

### 4. Finding the Newline

After each read operation, `to_find_newline()` searches the accumulated line for a newline character.

If a newline is found, the function has enough content to return a complete line.

If no newline is found, the function continues reading and accumulating content.

### 5. Preserving Remaining Content

When a newline is found, `to_clear_buffer()` updates the static buffer.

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

1. **Validate the input:** Check whether the file descriptor and `BUFFER_SIZE` are valid.
2. **Check the static buffer:** If unread content exists, append it to the line being constructed.
3. **Search for a newline:** Use `to_find_newline()` to check whether a complete line is available.
4. **Read more content:** If no newline is found, call `read()` to retrieve another chunk.
5. **Append the content:** Use `ft_strjoin()` to concatenate the new chunk with the accumulated line.
6. **Repeat:** Continue reading until a newline is found or EOF is reached.
7. **Extract the line:** Return the accumulated content when a complete line is available.
8. **Update the buffer:** Use `to_clear_buffer()` to preserve any unread content for the next call.
9. **Handle EOF:** Return the remaining content if it exists; otherwise, return `NULL`.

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

It iterates through the string until it reaches the null terminator.

Used to determine string lengths before allocating memory or copying content.

#### `ft_strlcpy(char *dst, const char *src, size_t size)`

```c
size_t ft_strlcpy(char *dst, const char *src, size_t size);
```

Copies a string from `src` to `dst`, ensuring that the destination is null-terminated when `size` is greater than zero.

It copies at most `size - 1` characters and returns the total length of the source string.

Used by `ft_strjoin()` to copy the contents of both strings into the newly allocated destination.

#### `ft_strjoin(char const *s1, char const *s2)`

```c
char *ft_strjoin(char const *s1, char const *s2);
```

Concatenates two strings into a newly allocated string.

It calculates the length of both strings, checks for potential size overflow, allocates enough memory for the combined content and null terminator, and copies both strings into the new allocation.

Returns the resulting string or `NULL` if an argument is invalid or memory allocation fails.

Used to accumulate the content retrieved by successive `read()` calls.

#### `to_find_newline(const char *s)`

```c
ssize_t to_find_newline(const char *s);
```

Searches a string for the first occurrence of the newline character (`\n`).

Returns the index of the newline character if found, or `-1` if no newline exists.

Used to determine when enough content has been read to return a complete line.

#### `to_clear_buffer(char *s)`

```c
void to_clear_buffer(char *s);
```

Updates the buffer after a line has been extracted.

It searches for the first newline character, moves past it, and shifts all remaining characters to the beginning of the string.

This ensures that unread content is preserved for the next function call.

## Memory Management

Memory management is an important aspect of this project because it relies on dynamic allocation.

The implementation must ensure that:

- Every successful allocation is eventually released when it is no longer needed.
- Temporary strings are freed after their contents have been transferred.
- Previously allocated strings are freed when replaced by newly allocated strings.
- The returned line remains valid until the caller frees it.
- Memory is properly released when an error occurs.
- No memory leaks or invalid memory accesses occur.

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

## Edge Cases

The implementation should handle the following situations:

| Case | Expected behavior |
|---|---|
| Empty file | Return `NULL`. |
| File containing one line | Return the line, then `NULL`. |
| Line ending with `\n` | Include `\n` in the returned string. |
| Last line without `\n` | Return the remaining content. |
| Multiple consecutive newlines | Return each newline as an individual line. |
| Very long line | Continue reading until a newline or EOF is reached. |
| `BUFFER_SIZE=1` | Read one byte at a time. |
| Invalid file descriptor | Return `NULL`. |
| `read()` error | Return `NULL` and release allocated memory. |
| Different `BUFFER_SIZE` values | Maintain the expected behavior regardless of buffer size. |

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