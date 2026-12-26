#include "grader.h"

void list_append(list_t* l, int data){
    list_node_t* novo = malloc(sizeof(list_node_t));

    if(novo == NULL){
        return;
    }

    novo->data = data;
    novo->next = NULL;

    if(list_empty(l)){
        l->head = novo;
    } else {
        l->tail->next = novo;
    }

    l->tail = novo;

    l->size++;
}