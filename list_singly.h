/*
 * list_singly.h - singly linked list.
 *
 * Every node points to its successor; the last node's next is NULL.
 * The list struct caches the element count, so size queries are O(1).
 */
#ifndef LIST_SINGLY_H
#define LIST_SINGLY_H

#include <stddef.h>

/* Every operation that can fail returns one of these codes. */
typedef enum {
    CDS_OK = 0,        /* operation succeeded                  */
    CDS_ERR_NULL,      /* a required pointer argument was NULL */
    CDS_ERR_ALLOC,     /* malloc failed                        */
    CDS_ERR_RANGE      /* index outside [0, size]              */
} cds_status;

typedef struct cds_sll_node {
    int                  data;
    struct cds_sll_node *next;
} cds_sll_node;

typedef struct {
    cds_sll_node *head;
    size_t        size;
} cds_sll;

/* Prepare an empty list. Must be called before any other operation. */
void cds_sll_init(cds_sll *list);

/* Insert value at the front. O(1). */
cds_status cds_sll_push_front(cds_sll *list, int value);

/* Insert value at the back. O(n). */
cds_status cds_sll_push_back(cds_sll *list, int value);

/* Insert value so that it ends up at position index.
 * index == size appends. Returns CDS_ERR_RANGE if index > size. */
cds_status cds_sll_insert_at(cds_sll *list, size_t index, int value);

#endif /* LIST_SINGLY_H */
