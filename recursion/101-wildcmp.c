#include "main.h"

/**
 * wildcmp - Compares two strings, where s2 may contain wildcards
 * @s1: The string to compare
 * @s2: The pattern, where '*' replaces any string, even an empty one
 *
 * Return: 1 if the strings can be considered identical, otherwise 0
 */
int wildcmp(char *s1, char *s2)
{
	if (*s1 == '\0' && *s2 == '\0')
		return (1);
	if (*s2 == '*')
		return (wildcmp(s1, s2 + 1) || (*s1 !=  '\0' && (wildcmp(s1 + 1, s2))));
	if (*s1 !=  '\0' && *s1 == *s2)
		return (wildcmp(s1 + 1, s2 + 1));
	return (0);
}
