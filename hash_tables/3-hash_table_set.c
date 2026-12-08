
#include "hash_tables.h"
#include <stdlib.h>
#include <string.h>

/**
 * add_node - Adds a new node to the hash table
 * @ht: The hash table
 * @key: The key
 * @value: The value
 * @index: The index in the array
 *
 * Return: 1 if successful, 0 otherwise
 */
static int add_node(hash_table_t *ht, const char *key, const char *value,
		    unsigned long int index)
{
	hash_node_t *node;
	char *key_copy, *value_copy;

	key_copy = strdup(key);
	if (key_copy == NULL)
		return (0);

	value_copy = strdup(value);
	if (value_copy == NULL)
	{
		free(key_copy);
		return (0);
	}

	node = malloc(sizeof(hash_node_t));
	if (node == NULL)
	{
		free(key_copy);
		free(value_copy);
		return (0);
	}

	node->key = key_copy;
	node->value = value_copy;
	node->next = ht->array[index];
	ht->array[index] = node;

	return (1);
}

/**
 * update_value - Updates an existing key's value
 * @node: The existing node
 * @value: The new value
 *
 * Return: 1 if successful, 0 otherwise
 */
static int update_value(hash_node_t *node, const char *value)
{
	char *new_value;

	new_value = strdup(value);
	if (new_value == NULL)
		return (0);

	free(node->value);
	node->value = new_value;

	return (1);
}

/**
 * hash_table_set - Adds or updates an element in a hash table
 * @ht: The hash table
 * @key: The key
 * @value: The value associated with the key
 *
 * Return: 1 if successful, 0 otherwise
 */
int hash_table_set(hash_table_t *ht, const char *key, const char *value)
{
	unsigned long int index;
	hash_node_t *node;

	if (ht == NULL || key == NULL || key[0] == '\0' || value == NULL)
		return (0);

	index = key_index((const unsigned char *)key, ht->size);
	node = ht->array[index];

	while (node != NULL)
	{
		if (strcmp(node->key, key) == 0)
			return (update_value(node, value));
		node = node->next;
	}

	return (add_node(ht, key, value, index));
}
