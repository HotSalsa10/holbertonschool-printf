#include "main.h"

/**
 * print_spec - prints what a specifier asks for
 * @c: character after the %
 *
 * Return: number of characters printed
 */
int print_spec(char c)
{
	if (c == '%')
		return (_putchar('%'));
	_putchar('%');
	_putchar(c);
	return (2);
}
