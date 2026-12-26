#include <stdio.h>
#include <stdlib.h>

typedef struct{
    char nome[31];
    int total;
} Piloto; 

void bubble_sort(Piloto pilotos[], size_t size){

    int trocas = 1;

    for(int i=0; i<size-1 && trocas; i++){
        trocas = 0;
        for(int j=0; j<size-i-1; j++){
            if(pilotos[j].total > pilotos[j+1].total){
                int aux = pilotos[j].total;
                pilotos[j].total = pilotos[j+1].total;
                pilotos[j+1].total = pilotos[j].total;

            }
        }
    }
}

int main(){

    int n;
    scanf("%d", &n);

    Piloto pilotos[n];

    for(int i=0; i<n; i++){
        scanf("%s", pilotos[i].nome);

        int ss1, mmm1, ss2, mmm2, ss3, mmm3;
        scanf("%d.%d %d.%d %d.%d", &ss1, &mmm1, &ss2, &mmm2, &ss3, &mmm3);

        int parcial1 = ss1*100 + mmm1;
        int parcial2 = ss2*100 + mmm2;
        int parcial3 = ss3*100 + mmm3;

        pilotos[i].total = parcial1 + parcial2 + parcial3;
    }

    bubble_sort(pilotos, n);

    for(int i=0; i<n; i++){
        int minutos = pilotos[i].total/60000;
        int segundos = (pilotos[i].total % 6000) / 1000;
        int milissegundos = pilotos[i].total % 1000;

        printf("%d. &s - %d:%02d:%03d\n", i+1, pilotos[i].nome, minutos, segundos, milissegundos);
    }

    return 0;

}
