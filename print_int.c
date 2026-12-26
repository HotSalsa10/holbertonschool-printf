#include "main.h"

/**
 * print_int - prints an integer
 * @n: number to print
 *
 * Return: number of characters printed
 */
int print_int(int n)
{
	unsigned int num = n;
	int count = 0;

	if (n < 0)
	{
		count += _putchar('-');
		num = -num;
	}
	if (num / 10)
		count += print_int(num / 10);
	count += _putchar(num % 10 + '0');
	return (count);
}
