# Welcome to My Printf
***

## Task
The objective of this project is to create a simplified version of the standard C library function printf. The primary challenge lies in handling a variable number of arguments and accurately converting different data types for output. This requires a deep understanding of variadic functions and low-level I/O operations.

## Description
This project solves the problem by implementing a modular my_printf function. The solution uses stdarg.h to process arguments and the write(2) system call for low-level I/O. Helper functions convert numbers to strings in various bases, ensuring a robust and well-structured approach.

## Installation
Since the project consists of a single C file, no installation is necessary. You can simply compile the source code with a standard C compiler. The command below, using the required compiler flags, will create an executable file from the my_printf.c source code.

gcc -Wall -Wextra -Werror my_printf.c -o my_printf

## Usage
To use the function, include the source file in your main file. The example below demonstrates its usage. Compile your test file and run the resulting executable from the command line to see how it works.

#include "my_printf.c"

int main() {
    my_printf("Hello, world!\n");
    my_printf("The answer is %d.\n", 42);
    my_printf("My name is %s and I am %d years old.\n", "Bill", 25);
    my_printf("Character: %c, Hex: %x, Octal: %o, Unsigned: %u\n", 'A', 255, 64, 100);
    int num = 1000;
    my_printf("The address of num is %p\n", &num);
    return 0;
}




### The Core Team
DONGMO KENFACK BRAYANNE

<span><i>Made at <a href='https://qwasar.io'>Qwasar SV -- Software Engineering School</a></i></span>
<span><img alt='Qwasar SV -- Software Engineering School's Logo' src='https://storage.googleapis.com/qwasar-public/qwasar-logo_50x50.png' width='20px' /></span>
