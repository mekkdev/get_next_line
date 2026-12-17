
*This project has been created as part of the 42 curriculum by himekkao.*

# Get Next Line

## Description

Get Next Line is a project from the 42 curriculum written in C.

The goal of this project is to create a function that reads a file descriptor line by line.

The function returns one line each time it is called, allowing the user to read a file progressively instead of reading its entire content at once.

## Instructions

### Compilation

Compile the source files using:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
get_next_line.c get_next_line_utils.c
```

You can change `BUFFER_SIZE` to test the function with different buffer sizes.

### Usage

Include the header file in your program:

```c
#include "get_next_line.h"
```

Call the function repeatedly to read the file line by line:

```c
char *line;

while ((line = get_next_line(fd)) != NULL)
{
    printf("%s", line);
    free(line);
}
```

The returned line must be freed after use.

## Algorithm

The algorithm reads data from a file descriptor using the `read()` function.

It uses a buffer to store the data read. The function continues reading until it finds a newline character (`\n`) or reaches the end of the file.

A static variable is used to keep the remaining data between function calls. This allows the function to return one line at a time without losing the data that has already been read.

Once a line is found, it is returned to the caller, and the remaining data is kept for the next call.

This approach allows files to be read progressively, even when a line is longer than the buffer size.

## Resources

### References

- **Peer learning:** Collaborative discussions and knowledge sharing with peers to explore concepts and exchange different approaches.
- **Excalidraw:** Used to visualize concepts, processes, and relationships between components, making complex ideas easier to understand.

### AI Usage

AI was used as a learning and clarification tool to deepen my understanding of the concepts involved in the project.

Examples of its use include:

- **Step-by-step explanations:** Breaking down complex concepts and processes into smaller, manageable steps rather than tackling everything at once.
- **C concepts:** Clarifying concepts related to file reading, memory management, and the behavior of relevant system calls.
- **Documentation:** Improving the clarity and organization of the README, including explanations of the algorithm and project concepts.

As a neurodivergent learner, I benefit from incremental explanations and visual representations that help me process complex information without becoming overwhelmed.
