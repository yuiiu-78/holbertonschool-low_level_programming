#include "main.h"

/**
 * _prime_helper - Checks whether a number has a divisor.
 * @n: The number to check.
 * @divisor: The current divisor.
 *
 * Return: 1 if prime, otherwise 0.
 */
int _prime_helper(int n, int divisor)
{
	if (divisor * divisor > n)
		return (1);

	if (n % divisor == 0)
		return (0);

	return (_prime_helper(n, divisor + 1));
}

/**
 * is_prime_number - Checks if an integer is a prime number.
 * @n: The number to check.
 *
 * Return: 1 if n is prime, otherwise 0.
 */
int is_prime_number(int n)
{
	if (n <= 1)
		return (0);

	return (_prime_helper(n, 2));
}
