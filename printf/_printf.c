#include "main.h"

/**
 * print_char - prints a character
 * @c: character to print
 *
 * Return: 1 on success, -1 on failure
 */
int print_char(char c)
{
	return (write(1, &c, 1) == 1 ? 1 : -1);
}

/**
 * print_string - prints a string
 * @str: string to print
 *
 * Return: number of characters printed
 */
int print_string(char *str)
{
	int count = 0;

	if (str == NULL)
		str = "(null)";

	while (str[count] != '\0')
	{
		if (print_char(str[count]) == -1)
			return (-1);
		count++;
	}

	return (count);
}

/**
 * print_number - prints an integer
 * @n: integer to print
 *
 * Return: number of characters printed
 */
int print_number(int n)
{
	unsigned int num;
	char digits[10];
	int count = 0, i = 0;

	if (n < 0)
	{
		if (print_char('-') == -1)
			return (-1);
		count++;
		num = (unsigned int)(-(n + 1)) + 1;
	}
	else
	{
		num = (unsigned int)n;
	}

	do {
		digits[i++] = (num % 10) + '0';
		num /= 10;
	} while (num > 0);

	while (i > 0)
	{
		if (print_char(digits[--i]) == -1)
			return (-1);
		count++;
	}

	return (count);
}

/**
 * handle_specifier - handles format conversion
 * @specifier: conversion character
 * @args: variadic arguments
 *
 * Return: number of characters printed
 */
int handle_specifier(char specifier, va_list args)
{
	if (specifier == 'c')
		return (print_char(va_arg(args, int)));

	if (specifier == 's')
		return (print_string(va_arg(args, char *)));

	if (specifier == 'd' || specifier == 'i')
		return (print_number(va_arg(args, int)));

	if (specifier == '%')
		return (print_char('%'));

	if (print_char('%') == -1)
		return (-1);

	if (print_char(specifier) == -1)
		return (-1);

	return (2);
}

/**
 * _printf - produces output according to a format
 * @format: format string
 *
 * Return: number of characters printed, or -1 on error
 */
int _printf(const char *format, ...)
{
	va_list args;
	int i, count = 0, result;

	if (format == NULL)
		return (-1);

	va_start(args, format);

	for (i = 0; format[i] != '\0'; i++)
	{
		if (format[i] == '%')
		{
			if (format[i + 1] == '\0')
			{
				va_end(args);
				return (-1);
			}
			result = handle_specifier(format[++i], args);
		}
		else
		{
			result = print_char(format[i]);
		}

		if (result == -1)
		{
			va_end(args);
			return (-1);
		}

		count += result;
	}

	va_end(args);
	return (count);
}
