#include "grader.h"
#include <assert.h>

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
    novo->next == NULL;

    if(list_empty(l)){
        l->head = novo;
    } else {
        l->tail->next = novo;
    }

    l->tail = novo;

    l->size++;
}

void list_insert(list_t* l, int data, size_t i){
   
    assert(i <= list_size(l));

    if (list_empty(l) || i == 0) {
        list_prepend(l, data);
    }
    else if (i == list_size(l)) {
        list_append(l, data);
    }
    else {
     list_node_t* novo = malloc(sizeof(list_node_t));

     if (novo == NULL) {
        return;
     }
     
     novo->data = data;
     novo->next == NULL; 

     list_node_t *aux = l->head;
     size_t k;

     for(k=0; k < i-1; k++) {
        aux = aux->next;
     }

     novo->next = aux->next;
     aux->next = novo;

     l->size++;
    }
}



        
  

     
   
