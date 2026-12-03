*This project has been created as part of the 42 curriculum by yhayyani.*

# get_next_line

## Description

**get_next_line** is a C function that returns one line at a time from a file
descriptor, so repeated calls in a loop read a whole file (or standard input)
line by line.

```c
char *get_next_line(int fd);
```

- Returns the line that was read, **including the terminating `\n`**, except
  for the last line when the file does not end with a newline.
- Returns `NULL` when there is nothing left to read, or when an error occurs.
- Works on regular files, standard input, pipes and any other readable file
  descriptor.
- Works for any `BUFFER_SIZE` (1, 42, 9999, 10000000, ...).

The goal of the project is to learn about file descriptors, the `read()`
system call, buffering, dynamic memory management, and **static variables**
(memory that persists between calls).

Allowed external functions: `read`, `malloc`, `free`.
Forbidden: `lseek`, `libft`, global variables.

### Files

| File | Content |
|---|---|
| `get_next_line.c` | `get_next_line()` and its static helpers |
| `get_next_line_utils.c` | `ft_strlen`, `ft_strchr`, `ft_strjoin`, `gnl_free` |
| `get_next_line.h` | prototypes and the default `BUFFER_SIZE` |

## Instructions

### Compilation

The buffer size is set at compile time with `-D BUFFER_SIZE=n`:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c
```

If the flag is omitted, `BUFFER_SIZE` defaults to `42` (defined in
`get_next_line.h`).

### Usage example

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int main(void)
{
    int     fd;
    char    *line;

    fd = open("file.txt", O_RDONLY);
    if (fd < 0)
        return (1);
    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);             /* the caller owns the returned line */
    }
    close(fd);
    return (0);
}
```

Reading from standard input works the same way with `fd = 0`.

## Algorithm

### Idea

A single `read()` call returns `BUFFER_SIZE` bytes, which has no relation with
where lines start and end. One read may contain half a line, exactly one
line, or many lines. So the function needs a place to keep the bytes that were
read but not yet returned. That place is a **static variable**, `stash`: a
heap string that survives between calls.

Each call to `get_next_line(fd)` does three steps:

1. **`read_to_stash`**: read from `fd` into a temporary buffer of
   `BUFFER_SIZE` bytes and append it to the `stash`, **until the stash
   contains a `\n` or `read()` reaches EOF**. If the stash already contains a
   `\n` from a previous call, no `read()` is done at all.
2. **`extract_line`**: copy from the start of the stash up to and including
   the first `\n` (or to the end of the stash if there is none) into a new
   string. That string is the return value.
3. **`update_stash`**: replace the stash by what remains after the extracted
   line. If nothing remains, free the stash and set it to `NULL`.

```
stash after call 1:  "hello\nwor"      read "hello\nwor" (BUFFER_SIZE = 9)
  returned line:     "hello\n"
  new stash:         "wor"
call 2: no '\n' in stash -> read "ld\nabc..." -> stash "world\nabc..."
  returned line:     "world\n"
  new stash:         "abc..."
```

### Why this design

- **Reads as little as possible.** The loop stops at the first buffer that
  contains a `\n`, so the whole file is never loaded in memory (as the subject
  requires). At most `BUFFER_SIZE - 1` extra bytes beyond the line are kept.
- **Correct for any `BUFFER_SIZE`.** The loop does not assume one read equals
  one line. With `BUFFER_SIZE=1` it loops once per character; with a huge
  value it reads everything available in one call and the remainder stays in
  the stash. The temporary buffer is on the **heap**, so a huge value cannot
  overflow the stack, and the kernel only commits pages that `read()` really
  fills.
- **Short reads are handled.** `read()` may return fewer bytes than asked
  (pipes, terminals). The code only uses the `ret` bytes actually returned and
  null-terminates at `buffer[ret]`.
- **Simple ownership.** The static `stash` is the only state. The returned
  line is a separate allocation that the caller frees. Every intermediate
  allocation (`buffer`, old stash after a join, old stash after an update) is
  freed on every path, including allocation and read errors.
- **Edge cases:**
  - `read()` returns `0` and the stash is empty -> `NULL` (EOF).
  - `read()` returns `0` with leftover data without `\n` -> that data is
    returned as the last line, without `\n`.
  - `read()` returns `-1` -> the stash is freed and `NULL` is returned.
  - `fd < 0` or `BUFFER_SIZE <= 0` -> `NULL`.
  - `malloc` failure -> everything is freed and `NULL` is returned.

### Complexity

Let `n` be the length of a line and `B` the `BUFFER_SIZE`. Each call performs
about `n / B` reads. Appending to the stash with `ft_strjoin` copies the
existing stash each time, so a single very long line costs `O(n² / B)` in
copying. For normal line lengths this is negligible, and the approach keeps
the code simple and the memory handling easy to verify. Extracting the line
and updating the stash are both `O(n)` for the line and the remainder.

### Limitations

As allowed by the subject, behavior is undefined if the file is modified
between calls before `read()` reaches EOF, and when reading a binary file
(data containing `\0` bytes is treated as the end of a string).

## Resources

### References

- `man 2 read`, `man 2 open`, `man 3 malloc`, `man 3 free`, `man 7 pipe`
- Kerrisk, M. *The Linux Programming Interface*, chapter 4 (File I/O)
- Bryant & O'Hallaron, *Computer Systems: A Programmer's Perspective*
  (system-level I/O, virtual memory, dynamic memory allocation)
- Kernighan & Ritchie, *The C Programming Language* (storage classes,
  strings)
- C11 standard, section 6.2.4 (storage durations of objects)
- Wikipedia: "File descriptor", "Static variable", "Data buffer"
- https://myblog.0xj3sus.workers.dev/articles/linux-file-descriptors

### Use of AI

AI (Claude) was used **after** the code was written, for the following
tasks only:

- reviewing the finished code and running stress tests (several buffer sizes,
  edge-case files, stdin, invalid fds, AddressSanitizer and valgrind);
- explaining the low-level theory (file descriptors, `read()`, memory layout,
  heap and virtual memory) and suggesting what to read;
- drafting this README.

The algorithm and the implementation of `get_next_line` were written by me,
and I can explain and justify every part of it.
