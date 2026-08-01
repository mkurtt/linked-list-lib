#include <stdlib.h>

#include "list_singly.h"

void cds_sll_init(cds_sll *list)
{
    if(list == NULL){
        return;
    }
    list->head = NULL;
    list->size = 0;
}

cds_status cds_sll_push_front(cds_sll *list, int value)
{
    if(list == NULL){
        return CDS_ERR_NULL;
    }
    cds_sll_node *temp = malloc(sizeof(cds_sll_node));
    if(temp == NULL){
        return CDS_ERR_ALLOC;
    }
    temp->data = value;
    temp->next = list->head;
    list->head = temp;
    list->size++;
    return CDS_OK;
}

cds_status cds_sll_push_back(cds_sll *list, int value)
{
    if(list == NULL){
        return CDS_ERR_NULL;
    }
    cds_sll_node *temp = list->head;
    if(temp == NULL){
        return cds_sll_push_front(list, value);
    }
    while(temp->next != NULL){
        temp = temp->next;
    }
    cds_sll_node *new = malloc(sizeof(cds_sll_node));
    if(new == NULL){
        return CDS_ERR_ALLOC;
    }
    new->data = value;
    new->next = NULL;
    temp->next = new;
    list->size++;
    return CDS_OK;
}

cds_status cds_sll_insert_at(cds_sll *list, size_t index, int value)
{
    if(list == NULL){
        return CDS_ERR_NULL;
    }
    if(index == 0){
        return cds_sll_push_front(list, value);
    }
    cds_sll_node *temp = list->head;
    if(temp == NULL){
        return CDS_ERR_RANGE;
    }
    size_t i = 0;
    while(i < index - 1 && temp != NULL){
        temp = temp->next;
        i++;
    }
    if(temp == NULL){
        return CDS_ERR_RANGE;
    }
    cds_sll_node *temp2 = malloc(sizeof(cds_sll_node));
    if(temp2 == NULL){
        return CDS_ERR_ALLOC;
    }
    temp2->data = value;
    temp2->next = temp->next;
    temp->next = temp2;
    list->size++;
    return CDS_OK;
}
