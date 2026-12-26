#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

typedef struct {
    char name[31];
    int pid;
    int time;
} processo;

typedef struct fila_t {
    processo fila[1001];
    size_t frente;
    size_t tras;
    size_t tamanho;
} fila_t;

void enfileirar(fila_t *f, processo p) {
        f->tras = (f->tras + 1) % 1001;
        f->fila[f->tras] = p;
        f->tamanho++;  
}

processo desenfileirar(fila_t *f) {

    assert(f->tamanho > 0); 

    f->frente = (f->frente + 1) % 1001;
    processo p = f->fila[f->frente];
    f->tamanho--;
    return p;

}

int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    
    processo *processos = malloc(sizeof(processo) * n);

    for (int i = 0; i < n; i++) {
        scanf("%s %d %d", processos[i].name, &processos[i].pid, &processos[i].time);
    }

    fila_t f;
    f.frente = 0;
    f.tras = 0;
    f.tamanho = 0;

    for (int i = 0; i < n; i++) {
        enfileirar(&f, processos[i]);
    }

    int tempo_atual = 0;

    while(f.tamanho > 0) {
        processo p = desenfileirar(&f);

        if (p.time <= q) {
            tempo_atual += p.time;
            printf("%s %d %d ms\n", p.name, p.pid, tempo_atual);
        } else {
            tempo_atual += q;
            p.time -= q;
            enfileirar(&f, p);
        }
    }

}