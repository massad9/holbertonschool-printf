#include "main.h"

/**
 * print_char - writes one character to stdout
 * @c: the character
 *
 * Return: number of characters printed
 */
int print_char(char c)
{
	return (write(1, &c, 1));
}

/**
 * print_string - writes a string to stdout
 * @s: the string
 *
 * Return: number of characters printed
 */
int print_string(char *s)
{
	int i;

	if (s == NULL)
		s = "(null)";

	for (i = 0; s[i] != '\0'; i++)
		print_char(s[i]);

	return (i);
}

/**
 * print_format - handles the character that follows a '%'
 * @c: the conversion specifier
 * @args: pointer to the argument list
 *
 * Return: number of characters printed
 */
int print_format(char c, va_list *args)
{
	if (c == 'c')
		return (print_char(va_arg(*args, int)));
	if (c == 's')
		return (print_string(va_arg(*args, char *)));
	if (c == '%')
		return (print_char('%'));
	if (c == 'd' || c == 'i')
		return (print_int(va_arg(*args, int)));

	/* unknown specifier: print it as it is */
	print_char('%');
	print_char(c);
	return (2);
}

/**
 * _printf - produces output according to a format
 * @format: the format string
 *
 * Return: number of characters printed, or -1 on error
 */
int _printf(const char *format, ...)
{
	va_list args;
	int i, count = 0;

	if (format == NULL)
		return (-1);

	va_start(args, format);
	for (i = 0; format[i] != '\0'; i++)
	{
		if (format[i] != '%')
		{
			count += print_char(format[i]);
			continue;
		}
		i++;
		if (format[i] == '\0')
		{
			count = -1;
			break;
		}
		count += print_format(format[i], &args);
	}
	va_end(args);

	return (count);
}
