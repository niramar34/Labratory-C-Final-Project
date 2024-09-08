#include "../header_files/table.h"

#include "../header_files/errors.h"


/* djb2 hash function to compute an index for the hash table */
unsigned long hash(const unsigned char *str) {
    unsigned long hash_value = 5381;
    int c;

    /* Compute the hash using bitwise operations */
    while ((c = *str++)) {
        hash_value = ((hash_value << 5) + hash_value) + c; /* hash_value * 33 + c */
    }

    return hash_value % TABLE_SIZE;
}

/* Insert a node into the hash table */
void insert(table source, node to_insert) {
    unsigned long index;
    node curr;

    /* Compute the hash index */
    index = hash((const unsigned char *)get_key(to_insert));

    curr = *(source + index);

    /* If the index is empty, insert the new node directly */
    if (curr == NULL) {
        *(source + index) = to_insert;
    }
    /* Otherwise, traverse to the end of the list at this index and insert the node */
    else {
        while (get_next(curr) != NULL) {
            curr = get_next(curr);
        }
        set_next(curr, to_insert);
    }
}

/* Search for a node by its key in the hash table */
node search(const table source, const char *key) {
    unsigned long index;
    node found;

    /* Compute the hash index */
    index = hash((const unsigned char *)key);

    /* Search the linked list at the computed index */
    found = search_node(*(source + index), key);

    /* Return the found node, or NULL if not found */
    return found != NULL ? found : NULL;
}

/* Free all the nodes in the hash table */
void free_table(table source) {
    int i;

    /* Loop through the table and free all lists */
    for (i = 0; i < TABLE_SIZE; i++) {
        if (source[i] != NULL) {
            free_list(source[i]);
        }
    }
}

int insert_with_validation(table src, table other, char *key, void *value, char *file_name, int line_count) {
    if (search(src, key) != NULL || search(other, key) != NULL) {
        print_err(ERROR_EXISTING_SYMBOL, file_name, line_count);
        return 0;
    }
    insert(src, create_node(key, value));
    return 1;
}

void update_data_values(table src, int IC) {
    int i;
    node curr;
    symbol val = NULL;
    for (i = 0; i < TABLE_SIZE; i++) {
        curr = src[i];
        while (curr != NULL) {
            val = (struct symbol *)get_value(curr);
            if (val->type[0]) {
                val->count += IC + 100;
            }
            curr = get_next(curr);
        }
    }
}