# printf

This is our own version of the printf function in C. It is called _printf and it prints with write.

It works with these:

- %c prints one character
- %s prints a string, and prints (null) if the string is NULL
- %d and %i print an integer
- %% prints a percent sign

If the letter after % is not one of these, it prints the % and the letter as they are. It returns the number of characters printed, or -1 if the format is NULL or ends with a single %.

## Requirements

- Compiled with gcc using the flags -Wall -Werror -Wextra -pedantic -std=gnu89
- Only write, malloc, free and the va_ macros are allowed
- No global variables and no more than 5 functions in a file
- The code follows the Betty style

Flags, field width, precision and length modifiers are not handled. Other specifiers like %x and %u are not handled too, and their argument is not used, so don't put them in the format.

## How to use it

Write a main.c in the same folder:

```c
#include "main.h"

int main(void)
{
	int len;

	len = _printf("Hello %s, you are number %d\n", "Saleh", 5);
	_printf("It printed %i characters\n", len);
	_printf("%c %d%%\n", 'A', -100);
	return (0);
}
```

Compile it and run it:

```
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -Wno-format *.c -o printf
./printf
```

It prints:

```
Hello Saleh, you are number 5
It printed 30 characters
A -100%
```

## Testing

I tested it by calling _printf and the real printf with the same format, then comparing the output and the return value. I used normal text, an empty string, a NULL string, 0, negative numbers, INT_MAX and INT_MIN.

One difference I found is a single % at the end. Both return -1, but _printf prints the text before it and the real one prints nothing.
