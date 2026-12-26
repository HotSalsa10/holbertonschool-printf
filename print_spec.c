#include "main.h"

/**
 * print_spec - prints what a specifier asks for
 * @c: character after the %
 * @args: list of arguments
 *
 * Return: number of characters printed
 */
int print_spec(char c, va_list args)
{
	switch (c)
	{
	case 'c':
		return (_putchar(va_arg(args, int)));
	case 's':
		return (print_string(va_arg(args, char *)));
	case 'd':
	case 'i':
		return (print_int(va_arg(args, int)));
	case '%':
		return (_putchar('%'));
	}
	_putchar('%');
	_putchar(c);
	return (2);
}
