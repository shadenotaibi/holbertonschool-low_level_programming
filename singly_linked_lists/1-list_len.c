#include "lists.h"
#include <stddef.h>
#include <stdio.h>

/**
 * list_len - returns the number of elements in a linked list
 * @h: pointer to the first node
 *
 * Return: number of nodes
 */
size_t list_len(const list_t *h)
{
	const list_t *current = h;
	size_t count = 0;

	while (current != NULL)
	{
		current = current->next;
		count++;
	}
	return (count);
}
