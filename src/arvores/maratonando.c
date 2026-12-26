#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int prazo;
    int valor;
} Curso;

int comparar(const void *a, const void *b) {
    Curso *c1 = (Curso *)a;
    Curso *c2 = (Curso *)b;
    return c1->prazo - c2->prazo;
}

typedef struct {
    int dados[10005];
    int tamanho;
} Heap;


void subir(Heap *h, int i) {
    while (i > 1 && h->dados[i] < h->dados[i/2]) {
        int temp = h->dados[i];
        h->dados[i] = h->dados[i/2];
        h->dados[i/2] = temp;
        i /= 2;
    }
}


void descer(Heap *h, int i) {
    while (2*i <= h->tamanho) {
        int menor = 2*i;

        if (menor + 1 <= h->tamanho &&
            h->dados[menor+1] < h->dados[menor]) {
            menor++;
        }

        if (h->dados[i] <= h->dados[menor])
            break;

        int temp = h->dados[i];
        h->dados[i] = h->dados[menor];
        h->dados[menor] = temp;

        i = menor;
    }
}

void inserir(Heap *h, int valor) {
    h->dados[++h->tamanho] = valor;
    subir(h, h->tamanho);
}

int removerMin(Heap *h) {
    int min = h->dados[1];
    h->dados[1] = h->dados[h->tamanho--];
    descer(h, 1);
    return min;
}

int main() {
    int N, M;
    scanf("%d %d", &N, &M);

    Curso cursos[10005];

    for (int i = 0; i < N; i++) {
        scanf("%d %d", &cursos[i].prazo, &cursos[i].valor);
    }

    qsort(cursos, N, sizeof(Curso), comparar);

    Heap h = {0};
    long long soma = 0;

    for (int i = 0; i < N; i++) {
        inserir(&h, cursos[i].valor);
        soma += cursos[i].valor;

        if (h.tamanho > cursos[i].prazo) {
            soma -= removerMin(&h);
        }
    }

    printf("%lld\n", soma);

    return 0;
}