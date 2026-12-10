#include "hash_tables.h"
#include <stdlib.h>
#include <string.h>

/**
 * add_node - adds a new node to the hash table
 * @ht: the hash table
 * @key: the key
 * @value: the value
 * @index: the array index
 *
 * Return: 1 on success, 0 on failure
 */
char *hash_table_get(const hash_table_t *ht, const char *key)
{
	unsigned long int index;
	hash_node_t *current;

	if (ht == NULL || key == NULL || *key == '\0')
		return (NULL);

	index = key_index((const unsigned char *)key, ht->size);
	current = ht->array[index];

	while (current != NULL)
	{
		if (strcmp(current->key, key) == 0)
			return (current->value);
		current = current->next;
	}

	return (NULL);
}
