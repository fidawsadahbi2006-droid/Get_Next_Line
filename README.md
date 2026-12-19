*This project has been created as part of the 42 curriculum by fdahbi.*

# Get Next Line

## Description

**Get Next Line (GNL)** is a 42 project that consists of writing a function that reads a file descriptor line by line.

The function returns one line at a time, including the newline character (`\n`) when present. It keeps track of the remaining content between calls, allowing the program to continue reading from where it stopped.

The project introduces important concepts such as:
- File descriptors.
- The `read()` system call.
- Static variables.
- Dynamic memory allocation.
- Buffer management and string manipulation.

## Instructions

### Compilation

Compile the mandatory part using:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
get_next_line.c get_next_line_utils.c main.c
```

Compile the bonus part using:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
get_next_line_bonus.c get_next_line_utils_bonus.c main.c
```

You can change `BUFFER_SIZE` to test different buffer sizes.

### Execution

Run the compiled program:

```bash
./a.out
```

The function prototype is:

```c
char *get_next_line(int fd);
```

- Returns the next line from the file descriptor.
- Includes `\n` if it is present.
- Returns `NULL` when there is nothing left to read or when an error occurs.

### Bonus

The bonus part supports:
- Managing multiple file descriptors simultaneously.
- Keeping track of each file descriptor's reading state independently.
- Using only one static variable.

The bonus files are:

- `get_next_line_bonus.c`
- `get_next_line_utils_bonus.c`
- `get_next_line_bonus.h`

## Algorithm

The project uses a **static stash and buffer-based reading algorithm**.

1. **Reading:** A buffer is allocated and `read()` is used to read a chunk of data from the file descriptor.
2. **Storing:** The newly read data is joined to the existing stash, which preserves previously read characters.
3. **Searching:** The stash is checked for a newline character (`\n`). Reading continues until a newline is found or the end of the file is reached.
4. **Extracting:** Once a complete line is available, it is extracted from the stash and returned.
5. **Updating:** The returned line is removed from the stash, while the remaining characters are preserved for the next function call.

This approach avoids losing data between calls and allows the function to handle lines longer than `BUFFER_SIZE`.

For the bonus part, a single static array of stashes is used. Each file descriptor has its own stash, allowing multiple files to be read independently without mixing their contents.

## Resources

- [42 Get Next Line Subject](https://cdn.intra.42.fr/pdf/pdf/XXXXX/en.subject.pdf)
- [read() — Linux Manual](https://man7.org/linux/man-pages/man2/read.2.html)
- [malloc() — Linux Manual](https://man7.org/linux/man-pages/man3/malloc.3.html)
- [Static Variables in C](https://www.geeksforgeeks.org/static-variables-in-c/)
- [File Descriptors](https://man7.org/linux/man-pages/man2/open.2.html)

### AI Usage

AI tools (ChatGPT) were used as learning and support tools during the project, mainly for:
- Understanding the `read()` system call and file descriptors.
- Understanding static variables and memory management.
- Discussing the reading algorithm and stash management.
- Drafting this README.md file

The implementation and testing were carried out by the student.

## Author
*fdahbi*