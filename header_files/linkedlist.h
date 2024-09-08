#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "utils.h"

/* Node structure definition */
typedef struct node *node;

/* Function Prototypes */

/*
 * Allocates memory for a new node, initializes it with the given key and value,
 * and returns the created node.
 * Input:
 *   - key: A string key to be copied and stored in the node
 *   - value: A pointer to the value to be stored in the node
 * Output:
 *   - Returns a pointer to the newly created node
 */
node create_node(const char *key, void *value);

/*
 * Inserts a new node with the given key and value at the end of the linked list.
 * Input:
 *   - key: A string key to be copied and stored in the node
 *   - value: A pointer to the value to be stored in the node
 *   - root: A pointer to the root node of the linked list
 */
void insert_node(const char *key, void *value, node *root);

/*
 * Searches for a node by its key in the linked list.
 * Input:
 *   - root: The root node of the linked list
 *   - key: The key to search for
 * Output:
 *   - Returns a pointer to the node if found, otherwise returns NULL
 */
node search_node(node root, const char *key);

/*
 * Frees all the nodes in the linked list, including their keys and values.
 * Input:
 *   - head: The root node of the linked list
 */
void free_list(node head);

/*
 * Getter for the next node in the linked list.
 * Input:
 *   - curr: The current node
 * Output:
 *   - Returns a pointer to the next node, or NULL if there is no next node
 */
node get_next(node curr);

/*
 * Getter for the key stored in the node.
 * Input:
 *   - curr: The current node
 * Output:
 *   - Returns a pointer to the key string, or NULL if the node is NULL
 */
char *get_key(node curr);

/*
 * Setter for the next node in the linked list.
 * Input:
 *   - curr: The current node
 *   - next: The node to be set as the next node
 */
void set_next(node curr, node next);

/*
 * Getter for the value stored in the node.
 * Input:
 *   - curr: The current node
 * Output:
 *   - Returns a pointer to the value, or NULL if the node is NULL
 */
void *get_value(node curr);

/*
 * Setter for the value stored in the node.
 * Input:
 *   - curr: The current node
 *   - value: The value to be stored in the node
 */
void set_value(node curr, void *value);

#endif /* LINKEDLIST_H */
