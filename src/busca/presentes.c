
#include <stdio.h>
#include <stdlib.h>

long long distribuir_chocolates(int caixas, long long maes, long long vetor[]) {
    long long esquerda = 1;              
    long long direita = vetor[0];      
    long long resposta = 0;

    for (int i = 1; i < caixas; i++) {
        if (vetor[i] > direita) direita = vetor[i];
    }

    while (esquerda <= direita) {
        long long meio = esquerda + (direita - esquerda) / 2;
        long long total = 0;

       
        for (int i = 0; i < caixas; i++) {
            total += vetor[i] / meio;
            if (total >= maes) break; 
        }

        if (total >= maes) {
            resposta = meio;          
            esquerda = meio + 1;      
        } else {
            direita = meio - 1;    
        }
    }

    return resposta;
}

int main() {
    int caixas;
    long long maes;
    scanf("%d %lld", &caixas, &maes);

    long long *vetor = (long long*) malloc(caixas * sizeof(long long));
    for (int i = 0; i < caixas; i++) {
        scanf("%lld", &vetor[i]);
    }

    printf("%lld\n", distribuir_chocolates(caixas, maes, vetor));

    free(vetor);
    return 0;
}
