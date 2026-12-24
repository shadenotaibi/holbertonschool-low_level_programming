#include "main.h"

/**
 * str_len - Returns the length of a string
 * @s: The string to measure
 * 
 * Return: The length of the string
 */
int str_len(char *s)
{
	if (*s == '\0')
		return (0);
	return (1 + str_len(s + 1));
}

/**
 * check - Helper function to check if a string is a palindrome
 * @s: The string to check
 * @start: The starting index
 * @end: The ending index
 * 
 * Return: 1 if the string is a palindrome, 0 otherwise
 */
int check(char *s, int start, int end)
{
	if (start >= end)
		return (1);
	if (*(s + start) != *(s + end))
		return (0);
	return (check(s, start + 1, end - 1));
}

/**
 * is_palindrome - Checks if a string is a palindrome
 * @s: The string to check
 * 
 * Return: 1 if the string is a palindrome, 0 otherwise
 */
int is_palindrome(char *s)
{
	if (*s == '\0' || *(s + 1) == '\0')
		return (1);
	return (check(s, 0, str_len(s) - 1));
}
