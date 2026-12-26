#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int valor;
    int posicao;
} elemento;

int main() {
    int n;
    scanf("%d", &n);

    int *v = malloc(sizeof(int) * n);
    for (int i = 0; i < n; i++){
        scanf("%d", &v[i]);
    }

    elemento *pilha = malloc(sizeof(elemento) * n);
    size_t topo = 0;

    for (int i = 0; i < n; i++){
        while (topo > 0 && pilha[topo-1].valor >= v[i]){
            topo--;
        }

    if (topo == 0) {
        printf("0 ");
    } else {
        printf("%d ", pilha[topo-1].posicao);
    }

    pilha[topo].valor = v[i];
    pilha[topo].posicao = i + 1;
    topo++;

    }

    free(v);
    free(pilha);
    return 0;

}