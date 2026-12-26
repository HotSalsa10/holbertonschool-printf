#include "main.h"

/**
 * _printf - prints text following a format
 * @format: text with the specifiers to print
 *
 * Return: number of characters printed, or -1 on error
 */
int _printf(const char *format, ...)
{
	va_list args;
	int i, count;

	if (format == NULL)
		return (-1);
	i = 0;
	count = 0;
	va_start(args, format);
	while (format[i] != '\0')
	{
		if (format[i] != '%')
			count += _putchar(format[i]);
		else
		{
			i++;
			if (format[i] == '\0')
			{
				va_end(args);
				return (-1);
			}
			count += print_spec(format[i], args);
		}
		i++;
	}
	va_end(args);
	return (count);
}
