#include "main.h"

/**
 * print_unsigned - writes an unsigned integer in base 10
 * @n: the number
 *
 * Return: number of characters printed
 */
int print_unsigned(unsigned int n)
{
	int count = 0;

	if (n / 10 != 0)
		count += print_unsigned(n / 10);

	return (count + print_char('0' + n % 10));
}

/**
 * print_int - writes a signed integer in base 10
 * @n: the number
 *
 * Return: number of characters printed
 */
int print_int(int n)
{
	unsigned int num = n;
	int count = 0;

	if (n < 0)
	{
		count += print_char('-');
		/* negate as unsigned so that INT_MIN does not overflow */
		num = -num;
	}

	return (count + print_unsigned(num));
}
