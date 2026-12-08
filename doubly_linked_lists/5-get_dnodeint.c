
#include "lists.h"
#include <stdlib.h>

/**
 * get_dnodeint_at_index - returns the node at a given index
 * @head: pointer to the first node
 * @index: index of the node, starting from 0
 *
 * Return: address of the node, or NULL if it does not exist
 */
dlistint_t *get_dnodeint_at_index(dlistint_t *head, unsigned int index)
{
    dlistint_t *current = head;
    unsigned int i = 0;

    while (current != NULL)
    {
        if (i == index)
        {
            return (current);
        }
        current = current->next;
        i++;
    }
    return (NULL);
}
