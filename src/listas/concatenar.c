#include "grader.h"

void list_concat(list_t *l1, list_t *l2){

    if (list_empty(l1) && list_empty(l2)) {
        return;
    }
    else if (list_size(l2) == 0 && list_size(l1) != 0){
        return;
    } 
    else if (list_size(l1) == 0 && list_size(l2) != 0) {
        l1->head = l2->head;
        l1->tail = l2->tail;
        l1->size = l2->size;
    }
    else {
        l1->tail->next = l2->head;
        l1->tail = l2->tail;
        l1->size += l2->size;
    }
}