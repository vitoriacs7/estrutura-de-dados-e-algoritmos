#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

typedef struct {
    int cabos[1001];
    size_t tamanho;
} fila_prioritaria_t;

void inserir_fila_prioritaria(fila_prioritaria_t *fp, int data) {

    fp->cabos[fp->tamanho] = data;
    fp->tamanho++;

    int i = fp->tamanho - 1;
    while (i > 0 && fp->cabos[i] < fp->cabos[(i-1)/2]) {
        int temp = fp->cabos[i];
        fp->cabos[i] = fp->cabos[(i-1)/2];
        fp->cabos[(i-1)/2] = temp;
        i = (i-1)/2;
    }
}

int remover_fila_prioritaria(fila_prioritaria_t *fp) {
     
  int remover = fp->cabos[0];
  fp->cabos[0] = fp->cabos[fp->tamanho - 1];
  fp->tamanho--;

  int i = 0;
  while (1) {
    int esq = 2*i + 1;
    int dir = 2*i + 2;
    int menor = i;

    if (esq < fp->tamanho && fp->cabos[esq] < fp->cabos[menor])
    menor = esq;

    if (dir < fp->tamanho && fp->cabos[dir] < fp->cabos[menor])
    menor = dir;

    if (menor == i)
    break;

    int temp = fp->cabos[i];
    fp->cabos[i] = fp->cabos[menor];
    fp->cabos[menor] = temp;
    i = menor;
  }

  return remover;

}

int main() {
  int n;
  scanf("%d", &n);

  fila_prioritaria_t fp;
  fp.tamanho = 0;

  for(int i = 0; i < n; i++){
    int cabo;
    scanf("%d", &cabo);
    inserir_fila_prioritaria(&fp, cabo);
  }

  int custo_total = 0;

  while (fp.tamanho > 1) {
    int menor1 = remover_fila_prioritaria(&fp);
    int menor2 = remover_fila_prioritaria(&fp);

    int custo = menor2;
    int novo_cabo = menor1 + menor2;

    custo_total += custo;
    inserir_fila_prioritaria(&fp, novo_cabo);
  }

  printf("%d\n", custo_total);
  
  return 0;

}