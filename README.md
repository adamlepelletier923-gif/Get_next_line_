*This activity has been created as part of the 42 curriculum by ajlidi*

## Description  
The purpose of this project is to implement a function capable of reading from a file descriptor and returning one line at a time.  
The function must handle input progressively, meaning it reads only what is necessary to reconstruct the next line instead of loading the entire file into memory. Each call returns the next available line, including the newline character (\n) when present.  
This project introduces the fundamentals of buffered reading, persistent memory, and line-based file processing in C.   
## Instructions  
**To use get_next_line in your project, include the header file:**  

#include "get_next_line.h"


**Then compile your program with the required source files:**  

cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c program.c


**Replace program.c with the name of your source file.**   
**You can define the buffer size during compilation to control how many bytes are read at once:**  

cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c program.c


**In this example, the function reads the file in blocks of 42 bytes.**  
You are free to adjust this value depending on your tests or implementation choices.  
  
**Resources**  
Understanding static variables in C: https://www.codequoi.com/variables-locales-globales-statiques-en-c/  
Preprocessor directives and error handling: https://en.cppreference.com/c/preprocessor/error  
Manual page for read(): https://man7.org/linux/man-pages/man2/read.2.html
  
AI (ChatGPT): Used only to assist in rewriting and improving the English phrasing of this README.   
## Description of the algorithm  

At first, the idea was to read the file one character at a time and stop as soon as a newline (\n) was found. While simple in theory, this approach quickly appeared inefficient because it would require too many system calls and constant memory reallocations.  
The implementation was then redesigned around block-based reading, using a fixed buffer size defined by BUFFER_SIZE.  
The function reads the file in chunks, stores the data temporarily, and scans each block for a newline character.  
If no newline is found, the entire block is appended to a dynamically growing string that stores the current line being built.  
If a newline is found, the function appends everything up to and including that newline, stops reading, and returns the completed line.  
This means the algorithm continues reading and storing data until one of two conditions is met:  
* a newline is encountered,  
* or the end of file is reached.  
Once a full line has been assembled, it is returned to the caller.  
  
A key part of the implementation is preserving the unused portion of the buffer after a newline is found.  
For example:  

['a', 'b', 'c', '\n', 'd', 'e', ...]


The function extracts:  

abc\n


The remaining unread characters:  

['d', 'e', ...]

must be kept for the next call.  
To do this, the unread portion is shifted and preserved in memory so the next execution can resume exactly where the previous one stopped.  
This mechanism ensures continuity across multiple calls and prevents unnecessary re-reading.  
