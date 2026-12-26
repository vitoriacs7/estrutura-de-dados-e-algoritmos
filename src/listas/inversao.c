#include "grader.h"

void list_reverse(list_t *l){

    if (list_empty(l) || list_size(l) == 1) {
        return;
    }
    else {
        list_node_t *anterior = NULL;
        list_node_t *atual = l->head;
        list_node_t *proximo = NULL;

        while (atual != NULL) {
            proximo = atual->next;
            atual->next = anterior;
            anterior = atual;
            atual = proximo;
        }

        l->tail = l->head;
        l->head = anterior;
    }
}

