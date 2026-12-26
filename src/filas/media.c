#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

typedef struct fila_t {
    double fila[100001];
    size_t frente;
    size_t tras;
    size_t tamanho;
} fila_t;

void enfileirar(fila_t *f, double n) {

    f->tras = (f->tras + 1) % 100001;
    f->fila[f->tras] = n;
    f->tamanho++;
}

double desenfileirar(fila_t *f) {

    assert(f->tamanho > 0);

    f->frente = (f->frente + 1) % 100001;
    f->tamanho--;
    return f->fila[f->frente];
}

int main() {
    int n, k;
    scanf("%d %d", &n, &k);

    fila_t f;
    f.frente = 0;
    f.tras = 0;
    f.tamanho = 0;

    double soma = 0.0;

    for (int i = 0; i < n; i++) {
        double elemento;
        scanf("%lf", &elemento);
        soma += elemento;
        enfileirar(&f, elemento);

        if (f.tamanho > k) {
            soma -= desenfileirar(&f);
        }

        printf("%.4f\n", soma / f.tamanho);
    }
}