# printf

This is our own version of the printf function in C. It is called _printf and it prints with write.

It works with these for now:

- %c prints one character
- %s prints a string, and prints (null) if the string is NULL
- %d and %i print an integer
- %% prints a percent sign

If the letter after % is not one of these, it prints the % and the letter as they are. It returns the number of characters printed, or -1 if the format is NULL or ends with a single %.

To compile it with your own main.c:

    gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -Wno-format *.c
