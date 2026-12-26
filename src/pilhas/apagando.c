#include <stdio.h>
#define MAX 100000

int main() {
    char numero[MAX + 1];
    char pilha[MAX + 1];
    int n, d;

    while (1) {

        scanf("%d %d", &n, &d);

        if (n == 0 && d == 0)
            break;

        scanf("%s", numero);

        int tam_pilha = 0;
        int apagados = 0;

        for(int i = 0; i < n; i++) {

            while (tam_pilha > 0 && pilha[tam_pilha - 1] < numero[i] && apagados < d) {
                tam_pilha--;
                apagados++;
            }

            pilha[tam_pilha] = numero[i];
            tam_pilha++;
        }

        while (apagados < d){
            tam_pilha--;
            apagados++;
        }

        for(int i = 0; i < tam_pilha; i++) {
            printf("%c", pilha[i]);
        }
        printf("\n");
    }

    return 0;
}