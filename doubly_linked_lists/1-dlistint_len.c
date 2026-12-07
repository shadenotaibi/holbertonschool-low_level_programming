#include "lists.h"
#include <stddef.h>
#include <stdio.h>

/**
 * dlistint_len - returns the number of elements in a doubly linked list
 * @h: pointer to the first node
 *
 * Return: number of nodes
 */
size_t dlistint_len(const dlistint_t *h)
{
	const dlistint_t *current = h;
	size_t count = 0;

	while (current != NULL)
	{
		current = current->next;
		count++;
	}
	return (count);
}
