# I asked an AI to review my printf and then tested what it said

## Introduction

At Holberton we had to write our own printf in C, called `_printf`. It prints with write and it handles %c, %s, %%, %d and %i. After that we had another project, where we give the code to an AI and ask it for a review, and then we review the AI.

The code is small, 5 .c files and one header. `_printf` reads the format one character at a time, and when it finds a % it sends the next character to a function called `print_spec`, which has a switch and calls the right function. I gave the AI all of the files. I didn't change the code after the review, because the goal here is to judge the review.

## Focus area

I chose error handling and edge cases.

printf doesn't know how many arguments you gave it, or their types. It only has the format string and it trusts it. So one wrong specifier can break the ones that come after it, and the compiler will not warn you about it when the function is your own. I think this is where a printf can look finished and still have bugs.

## AI prompt

I used Claude Sonnet 5.6. It could only read the code, it couldn't run it. This is the exact prompt, and after it I pasted the six files.

```
I'm a student at Holberton and this is our printf project in C (gnu89, only write, malloc, free and the va_ macros allowed). I pasted all the .c and .h files below.

Please act as a code reviewer. Don't rewrite the code, don't optimize it and don't give me fixed versions. I only want your review.

Tell me what you think about:
1. structure and readability (how the files and functions are split, names, comments)
2. logical correctness (does each specifier print what real printf prints, is the return value right)
3. memory safety and low level stuff (malloc/free, buffers, pointers, the va_list)
4. edge cases and undefined behavior (NULL format, NULL string with %s, a % at the end, unknown specifiers, INT_MIN, big numbers)
5. efficiency and design choices (how many write calls, buffering, anything you would have done differently and why)

For each problem you find, say which file and function it's in and how sure you are. If you're not sure about something, say so instead of guessing.
```

## Summary of the AI feedback

It said the code is readable and split well. It found two problems that it called real. The first is how I pass the `va_list` from `_printf` to `print_spec`, and the second is that nobody checks if write failed. It also said that one write call for each character is slow and that I should use a buffer.

For the edge cases it made a table and said they are all fine, for example a NULL format, a NULL string, INT_MIN, an unknown specifier and a % at the end. The rest was small things like using `const` and writing longer comments.

## Critical evaluation

The best point was the `va_list`. `_printf` gives it to `print_spec`, which uses `va_arg` on it, and then `_printf` continues with the same list. The AI said this works on 64 bit Linux but it's not guaranteed. I didn't know this. I compiled the code with -m32 and ran `_printf("%d %d\n", 1, 2)`, and it printed `1 1`. All my normal tests passed before, so I would not find this alone.

It was also right about write errors. I closed stdout and called `_printf("Hello")`, and it returned -5, because every failed write returns -1 and I add it to the count. But then the AI said the real printf returns a negative value in this case, and when I tried it the real one returned 5. printf puts the text in a buffer first, so the error came later, when I called fflush. So the problem in my code is real but the comparison was not correct.

It was also wrong about the % at the end. It said my code prints the text before it and returns -1, and that this matches glibc. The return value is the same, but for `"abc%"` mine prints `abc` and the real one prints nothing. I tested on glibc 2.44, maybe older versions are different.

The biggest problem is something it didn't say. It looked at `%r`, which is not a real specifier, and said my code does the same as glibc. That is true. But in my code `%x` goes to the same place as `%r`, and printf does know `%x`. My function prints `%x` as text and doesn't take its argument, so the next specifier takes the wrong one. `_printf("%x %s\n", 255, "hi")` crashes with a segmentation fault, because %s takes 255 and uses it as an address. The AI only said that missing features matter if my task asks for them. I don't agree, because a wrong output and a crash are not the same thing.

The other comments were correct but general. `const char *` is better, but it doesn't fix anything. The buffer is a good idea for speed, but we are not allowed to use global variables, so I would have to pass the buffer to every function, and the AI didn't talk about that.

## Reflection on AI as a reviewer

It was good at rules. The `va_list` problem is written in the C standard, and it knew the rule and explained it well. It was weaker when it talked about what the real printf does, and both of its mistakes were there. It can't run anything, so it says what printf should do.

It also gave a confidence level for each point because I asked for it. This helped me a little, but it was "high" on the unknown specifiers and that is the row that hides the crash.

In C I think the risk is that a wrong comment looks the same as a correct one. If I had read "matches glibc" and stopped there, I would believe my edge cases were finished.

## Conclusion

I would use AI again to review C code, but as a list of things to test. It showed me a bug that my tests could not show on my laptop. I would not trust it when it says that something is correct, and I would not use it alone for code where a crash is a security problem. For my printf, every useful thing I learned came from running the code after reading the review.
