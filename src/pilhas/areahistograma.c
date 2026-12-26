#include <stdio.h>
#include <stdint.h>

#define MAX 100000

void ler_entrada(int *n, int *vetor) {
    scanf("%d", n);

    for (int i = 0; i < *n; i++) {
        scanf("%d", &vetor[i]);
    }
}

void calcular_anterior_menor(int *vetor, int *anterior, int n) {
    int pilha[n];
    int tamanho = 0;

    for (int i = 0; i < n; i++) {

        while (tamanho > 0 && vetor[pilha[tamanho - 1]] >= vetor[i]) {
            tamanho--;
        }

        anterior[i] = (tamanho == 0) ? -1 : pilha[tamanho - 1];

        pilha[tamanho++] = i;
    }
}

void calcular_proximo_menor(int *vetor, int *proximo, int n) {
    int pilha[n];
    int tamanho = 0;

    for (int i = n - 1; i >= 0; i--) {

        while (tamanho > 0 && vetor[pilha[tamanho - 1]] >= vetor[i]) {
            tamanho--;
        }

        proximo[i] = (tamanho == 0) ? n : pilha[tamanho - 1];

        pilha[tamanho++] = i;
    }
}

void resolver(int *vetor, int n) {
    int anterior[n];
    int proximo[n];

    calcular_anterior_menor(vetor, anterior, n);
    calcular_proximo_menor(vetor, proximo, n);

    int64_t maior_area = 0;

    for (int i = 0; i < n; i++) {

        int esquerda = anterior[i];
        int direita = proximo[i];

        int64_t area_atual = (int64_t) vetor[i] * (direita - esquerda - 1);

        if (area_atual > maior_area) {
            maior_area = area_atual;
        }
    }

    printf("%ld\n", maior_area);
}

int main() {
    int n;
    int vetor[MAX];

    while (1) {

        ler_entrada(&n, vetor);

        if (n == 0)
            break;

        resolver(vetor, n);
    }

    return 0;
}