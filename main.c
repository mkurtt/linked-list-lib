#include <stdio.h>
#include <stdlib.h>

#include "list_singly.h"

/* Demo-only helpers. Printing and freeing are not part of the library yet,
 * so they live here until cds_sll_print and cds_sll_clear are written. */
static void print_list(const cds_sll *list)
{
    printf("[");
    for (const cds_sll_node *n = list->head; n != NULL; n = n->next) {
        printf("%d", n->data);
        if (n->next != NULL) {
            printf(" -> ");
        }
    }
    printf("]  (size = %zu)\n", list->size);
}

static void free_list(cds_sll *list)
{
    cds_sll_node *n = list->head;
    while (n != NULL) {
        cds_sll_node *next = n->next;
        free(n);
        n = next;
    }
    list->head = NULL;
    list->size = 0;
}

int main(void)
{
    cds_sll list;

    cds_sll_init(&list);
    printf("after init:            ");
    print_list(&list);

    cds_sll_push_back(&list, 10);
    cds_sll_push_back(&list, 20);
    printf("push_back 10, 20:      ");
    print_list(&list);

    cds_sll_push_front(&list, 5);
    printf("push_front 5:          ");
    print_list(&list);

    cds_sll_insert_at(&list, 1, 7);
    printf("insert_at index 1 = 7: ");
    print_list(&list);

    cds_sll_insert_at(&list, list.size, 99);
    printf("insert_at end = 99:    ");
    print_list(&list);

    /* Out of range: the list is left untouched. */
    if (cds_sll_insert_at(&list, 100, 1) == CDS_ERR_RANGE) {
        printf("insert_at index 100:   rejected with CDS_ERR_RANGE\n");
    }

    free_list(&list);
    return 0;
}
