# 📄 get_next_line | Line-by-Line File Reader in C

A lightweight C utility that reads from a file descriptor **one line at a time**, handling buffering and partial reads internally.
This project demonstrates low-level file I/O, memory management, and persistent state handling using static storage.

---

## ✨ Overview

Reading text streams safely in C can quickly become messy, especially when dealing with unknown file sizes or fragmented reads.
`get_next_line` solves this by providing a simple function:

```c
char *get_next_line(int fd);
```

Each call returns the **next line** from a file descriptor until EOF is reached.

This repository contains:

* A mandatory implementation
* A bonus version capable of handling **multiple file descriptors simultaneously**

The goal is to build a reusable utility that behaves predictably regardless of buffer size or input source (files, stdin, pipes, etc.).

---

## 🚀 Features

* ✅ Reads files **line by line**
* ✅ Handles partial reads and dynamic buffers
* ✅ Works with any valid file descriptor
* ✅ Preserves unread data between calls
* ✅ No global variables
* ✅ Bonus: supports **multiple file descriptors at once**

---

## 🧠 How It Works

The core idea is to maintain a persistent internal buffer between function calls.

### High-Level Algorithm

1. Read from the file descriptor into a temporary buffer.
2. Append new data to an internal storage string.
3. Stop reading once a newline (`\n`) is found or EOF is reached.
4. Extract one full line from storage.
5. Save any remaining data for the next call.

Instead of reading the entire file, the function reads only what is necessary, making it efficient for large files or streaming input.

Key concept:

* **Static storage** keeps leftover data between calls without using global variables.

---

## 🗂️ Project Structure

```
.
├── get_next_line.c
├── get_next_line_utils.c
├── get_next_line.h
│
├── get_next_line_bonus.c
├── get_next_line_utils_bonus.c
└── get_next_line_bonus.h
```

### Mandatory Version

* `get_next_line.c` – main logic
* `get_next_line_utils.c` – string helpers & memory utilities
* `get_next_line.h` – public interface

### Bonus Version

Adds support for multiple file descriptors by maintaining separate internal states.

---

## ⚙️ Compilation

You can define the buffer size at compile time:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 *.c
```

If no value is provided, a default buffer size is used.

The function is designed to behave consistently regardless of buffer size.

---

## 🧪 Usage Example

```c
#include <fcntl.h>
#include <stdio.h>
#include "get_next_line.h"

int main(void)
{
    int fd = open("example.txt", O_RDONLY);
    char *line;

    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }
    close(fd);
}
```

---

## 🔧 Technical Highlights

### Persistent Buffering

The function stores unread characters between calls, ensuring seamless line reconstruction even when reads split across multiple chunks.

### Memory Management

* Allocates only what is needed
* Frees temporary buffers correctly
* Avoids leaks and undefined behavior

### Flexible Input Sources

Works with:

* Regular files
* Standard input
* Pipes
* Any readable file descriptor

---

## ⭐ Bonus Implementation

The bonus version extends the design to handle multiple streams simultaneously.

Example scenario:

```c
get_next_line(fd1);
get_next_line(fd2);
get_next_line(fd1);
```

Each file descriptor keeps its own independent reading state.

This is achieved by associating stored data with the descriptor rather than using a single shared buffer.

---

## 📚 What This Project Demonstrates

* Low-level I/O with `read()`
* Dynamic memory handling in C
* Stateful function design
* Buffer management strategies
* Writing reusable C utilities

---

## 📝 Notes

* Behavior is undefined for binary files or when file contents change during reading.
* Performance and behavior may vary depending on `BUFFER_SIZE`.
* Designed as a minimal dependency utility, no external libraries required.

---

## 📌 Why This Project Matters

Even though reading lines sounds simple, implementing it correctly in C requires:

* Careful buffer logic
* Safe memory handling
* Efficient incremental reading

This repository showcases a clean, modular solution to a classic systems-programming problem — and serves as a strong example of building reliable utilities on top of low-level APIs.

---

## 📄 License

This project is licensed under the [MIT License](https://opensource.org/licenses/MIT). You are free to use, modify, and distribute this project with proper attribution.