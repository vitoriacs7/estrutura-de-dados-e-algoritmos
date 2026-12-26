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

void list_insertionsort_insert(list_t *l, int data) {
 
    if(list_empty(l) || data <= l->head->data){
        list_prepend(l, data);
    }
    else if (data >= l->tail->data) {
        list_append(l, data);
    }
    else {
        list_node_t *novo = malloc(sizeof(list_node_t));
        novo->data = data;

        list_node_t *aux = l->head;
        size_t k;

        while (aux->next->data < data) {
            aux = aux->next;
        }

        novo->next = aux->next;
        aux->next = novo;

         l->size++;
    }
}