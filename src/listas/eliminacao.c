#include <stdio.h>
#include <string.h>

int main() {
    int n, x;
    scanf("%d %d", &n, &x);

    char nomes[105][31];

    for(int i = 0; i < n; i++) {
        scanf("%s", nomes[i]);
    }

    int atual = 0;

    while(n > 1) {
        int eliminado = (atual + x - 1) % n;


        for(int i = eliminado; i < n - 1; i++) {
            strcpy(nomes[i], nomes[i + 1]);
        }

        n--;

        atual = eliminado % n;
    }

    printf("%s\n", nomes[0]);

    return 0;
}