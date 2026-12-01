*This project has been created as part of the 42 curriculum by baantoin.*

# Get_next_line

## Description

Get_next_line is a project from the 42 curriculum where the goal is to write a function that reads a file or input stream line by line.

The main objective is to understand file descriptors, the `read()` function, static variables and dynamic memory allocation in C.

The function returns one line at a time, including the newline character (`\n`) when present. Each subsequent call continues reading from where the previous call stopped, until the end of the file is reached.

The project also focuses on handling different buffer sizes, managing dynamically allocated memory and correctly preserving the remaining content between function calls.

### Function prototype

```c
char *get_next_line(int fd);
```

### How it works

The `get_next_line()` function uses a static variable to preserve the content read from the file between calls.

The reading process works as follows:

1. **Buffer allocation:** A temporary buffer of `BUFFER_SIZE + 1` bytes is allocated.
2. **Reading:** The `read()` function reads data from the file descriptor until a newline is found or the end of the file is reached.
3. **Content storage:** The newly read content is joined with the previously stored content.
4. **Line extraction:** Once a newline is found, the function extracts and returns the line.
5. **Remaining content:** Any content after the returned line is saved for the next call.
6. **Memory management:** Temporary allocations are freed when they are no longer needed.

If the end of the file is reached, the remaining content is returned as the last line, if any. Once everything has been read, the function returns `NULL`.

### Project functions

| Function | Description |
|---|---|
| `get_next_line` | Main function that returns the next line from a file descriptor. |
| `gnl_read_buffer` | Reads data from the file descriptor and joins it with the previously stored content. |
| `gnl_get_line` | Extracts the next line, including the newline character when present. |
| `gnl_get_rest` | Extracts and saves the remaining content for the next call. |
| `gnl_strjoin` | Allocates and concatenates two strings. |
| `gnl_strchr` | Checks whether the stored content contains a newline character. |
| `gnl_free` | Frees the stored content and resets the pointer. |

## Instructions

From the root of the repository:

Compile the project with:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c
```

The `BUFFER_SIZE` value can be changed to control how many bytes are read during each call to `read()`.

The default value is defined in `get_next_line.h`:

```c
# define BUFFER_SIZE 1024
```

## Usage

Include the header in your C project:

```c
#include "get_next_line.h"
```

Compile with:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c
```

## Resources

- `man 2 read` for understanding how to read from a file descriptor.
- `man 2 open` for opening files.
- `man 2 close` for closing file descriptors.
- `man 3 malloc` for dynamic memory allocation.
- C documentation for understanding static variables and memory management.
- Internet research and testing with different files and buffer sizes.

### Use of AI

AI was mainly used to understand some concepts related to file descriptors, static variables and memory management. It also helped explain how to handle the remaining content between successive calls to `get_next_line()`.

During testing, AI was used to think of different edge cases that could potentially break the function, such as empty files, files without a final newline, different buffer sizes and lines longer than the buffer. This helped identify and fix some edge cases.