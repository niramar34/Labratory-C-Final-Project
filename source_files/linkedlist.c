#include "../header_files/linkedlist.h"

struct node {
    char *key;
    void *value;
    struct node *next;
};

/* Function to allocate a new node */
node create_node(const char *key, void *value) {
    node new_node;

    /* Allocate memory for the new node */
    new_node = (node) my_malloc(sizeof(struct node));

    /* Duplicate the key string */
    new_node->key = strdup(key);

    /* Set value pointer and initialize next to NULL */
    new_node->value = value;
    new_node->next = NULL;

    return new_node;
}

/* Insert node at the end of the list */
void insert_node(const char *key, void *value, node *root) {
    node new, temp;

    /* Create a new node */
    new = create_node(key, value);

    /* If list is empty, new node is the root */
    if (*root == NULL) {
        *root = new;
    } else {
        temp = *root;

        /* Traverse to the last node */
        while (temp->next != NULL) {
            temp = temp->next;
        }

        /* Link the new node to the end */
        temp->next = new;
    }
}

/* Search for a node by key */
node search_node(node root, const char *key) {
    node curr;

    /* Iterate through the linked list */
    for (curr = root; curr != NULL; curr = curr->next) {
        if (strcmp(curr->key, key) == 0) {
            return curr;  /* Key found, return node */
        }
    }

    return NULL;  /* Key not found */
}

/* Free the entire linked list */
void free_list(node head) {
    node temp;

    /* Iterate and free nodes */
    while (head != NULL) {
        temp = head;
        head = head->next;

        /* Free the key */
        if (temp->key != NULL) {
            free(temp->key);
        }

        /* Free the value */
        if (temp->value != NULL) {
            free(temp->value);
        }

        /* Free the node itself */
        free(temp);
    }
}

/* Getter for the next node */
node get_next(node curr) {
    return (curr != NULL) ? curr->next : NULL;
}

/* Getter for the key of a node */
char *get_key(node curr) {
    return (curr != NULL) ? curr->key : NULL;
}

/* Setter for the next node */
void set_next(node curr, node next) {
    if (curr != NULL) {
        curr->next = next;
    }
}

/* Getter for the value of a node */
void *get_value(node curr) {
    return (curr != NULL) ? curr->value : NULL;
}

/* Setter for the value of a node */
void set_value(node curr, void *value) {
    if (curr != NULL) {
        curr->value = value;
    }
}
