#include "grader.h"


void list_prepend(list_t* l, int data){
    list_node_t* novo = malloc(sizeof(list_node_t));

    if(novo == NULL) {
        return;
    }

    novo->data = data;
    novo->next = l->head;

    l->head = novo;

    if(list_empty(l)) {
        l->tail = novo;
    }

    l->size++;

}

