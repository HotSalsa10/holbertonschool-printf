# AI code review analysis

I used Claude Sonnet 5.6 as the reviewer. The prompt is in prompt.txt and the full answer is in ai_review.txt.

## The codebase

The project has 5 .c files and one header. `_printf` reads the format one character at a time. A normal character goes to `_putchar`. After a % it gives the next character to `print_spec`, which is a switch that calls `_putchar`, `print_string` or `print_int`. Each function returns how many characters it printed and `_printf` adds them up.

It handles %c, %s, %%, %d and %i. Flags, width and precision were not required. We could only use write, malloc, free and the va_ macros, with no global variables and at most 5 functions in a file. The code doesn't use malloc or a buffer, so every character is its own write call.

## Focus area

Error handling and edge cases.

`_printf` can't know how many arguments it got or what types they are. It only has the format string, so if the format is wrong or has something it doesn't handle, the mistake can move to the arguments after it. The compiler doesn't check this for our own function, so the code has to decide what to do.

## Correct and useful

- It said passing `va_list` to `print_spec` and then using it again in `_printf` is not safe. I compiled with -m32 and `_printf("%d %d\n", 1, 2)` printed `1 1`. On 64 bit it prints `1 2`, so I would not see this in normal testing.
- It said write errors are ignored. With stdout closed, `_printf("Hello")` returned -5 because it adds -1 five times, and `_printf("%s", "Hello")` returned 5 even though nothing was printed.
- It said INT_MIN is correct because the number is negated as unsigned. I tested it and it matches printf.
- It said there is one write for each character. I counted 12 calls for a line of 12 characters.

## Superficial or generic

- Use `const char *` in `print_string`. True, but it changes nothing in how it works.
- Add more to the comments.
- Use a table of function pointers if there are many specifiers. We have five.
- The count can overflow after INT_MAX characters. True, but it needs more than 2 GB of output and I didn't test it.

## Incorrect or misleading

- It said a % at the end matches glibc. The return value is -1 in both, but for `"abc%"` ours prints `abc` and the real one prints nothing on my laptop (glibc 2.44).
- It said the real printf returns a negative value when the output fails. With stdout closed the real printf returned 5, and the error only came later from fflush, because printf keeps the text in a buffer first.
- It said unknown specifiers match glibc, and that missing flags only matter if the task asks for them. That is right for %r, but %x and %u go to the same place in our code and printf knows those. We print `%x` and don't take its argument, so the next specifier takes it. `_printf("%x %s\n", 255, "hi")` crashes because %s uses 255 as an address.

## Unsafe or technically invalid

I didn't find advice that would break the code. The buffer idea is missing something, because we can't use global variables, so the buffer would have to be passed to every function.

## Not sure

It said the `va_list` problem also happens on AArch64. I don't have one to test on.
