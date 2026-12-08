
#include "lists.h"

/**
 * sum_dlistint - returns the sum of all the data in a list
 * @head: pointer to the first node
 *
 * Return: sum of all node values, or 0 if the list is empty
 */
int sum_dlistint(dlistint_t *head)
{
	dlistint_t *current = head;
	int sum = 0;

	while (current != NULL)
	{
		sum += current->n;
		current = current->next;
	}
	return (sum);
}
