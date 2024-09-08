#ifndef TABLE_H
#define TABLE_H

#define TABLE_SIZE 100

#include "linkedlist.h"
#include "errors.h"


/* Type definition for the hash table, which is an array of linked list nodes */
typedef node table[TABLE_SIZE];

/*
 * djb2 - Fast hash function for strings.
 * Computes an index for the given string to be used in the hash table.
 * Input:
 *   - str: The string to be hashed
 * Output:
 *   - Returns the computed hash value as an unsigned long
 */
unsigned long hash(const unsigned char *str);

/*
 * Inserts a node into the hash table at the appropriate index based on the key.
 * Input:
 *   - source: The hash table where the node will be inserted
 *   - to_insert: The node to be inserted
 */
void insert(table source, node to_insert);

/*
 * Searches for a node in the hash table by its key.
 * Input:
 *   - source: The hash table where the search will be performed
 *   - key: The key to search for
 * Output:
 *   - Returns a pointer to the found node, or NULL if not found
 */
node search(const table source, const char *key);



/*
 * Frees all the nodes in the hash table, including any linked lists.
 * Input:
 *   - source: The hash table to be freed
 */
void free_table(table source);


/**
 * Inserts a key-value pair into a table with validation checks.
 * @param src The source table where the key-value pair will be inserted.
 * @param other Another table to check for validation purposes (e.g., to ensure the key is unique).
 * @param key The key to be inserted into the table.
 * @param value The value associated with the key.
 * @param file_name The name of the file where the insertion occurs (for error reporting).
 * @param line_count The line number where the insertion occurs (for error reporting).
 * @return 0 on success, or an error code on failure.
 */
int insert_with_validation(table src, table other, char *key, void *value, char *file_name, int line_count);

/**
 * Updates data values in the table based on the current instruction counter (IC).
 * @param src The table containing data values to be updated.
 * @param IC The current instruction counter used to update the data values.
 */
void update_data_values(table src, int IC);

#endif /* TABLE_H */
