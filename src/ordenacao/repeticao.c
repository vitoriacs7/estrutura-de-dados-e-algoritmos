#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static void merge(char (*v)[11], char (*v1)[11], char (*v2)[11], size_t size){

    size_t size_v1 = size/2;
    size_t size_v2 = size - size_v1;
    size_t i = 0;
    size_t j = 0;
    size_t k = 0;

    for(int i=0; j<size_v1 && k<size_v2; i++){

        if(strcmp(v1[j], v2[k]) <=0 ){
            strcpy(v[i], v1[j++]);
        }
        else {
            strcpy(v[i], v2[k++]);
        }
    }

    while (j<size_v1){
        strcpy(v[i++], v1[j++]);
    }

    while (k<size_v2){
        strcpy(v[i++], v2[k++]);
    }
}

void merge_sort(char (*v)[11], size_t size){

    size_t meio;

    if (size > 1){
        meio = size/2;

        char (*v1)[11] = malloc(sizeof(*v1) * meio);
        char (*v2)[11] = malloc(sizeof(*v2) * (size - meio));

        for(int i=0; i<meio; i++){
            strcpy(v1[i], v[i]);
        }

        for(int i=meio; i<size; i++){
            strcpy(v2[i-meio], v[i]);
        }

        merge_sort(v1, meio);
        merge_sort(v2, size-meio);
        merge(v, v1, v2, size);

        free(v1);
        free(v2);

    }
}

int main(){

    int n;
    scanf("%d", &n);

    char (*v)[11] = malloc(sizeof(*v) *  n);

    for(int i=0; i<n; i++){
        scanf("%s", v[i]);
    }

    merge_sort(v, n);

    int melhor_ocorrencia = 1;
    int ocorrencia = 1;
    int melhor = 0;

    for(int i=1; i<n; i++){
        if(strcmp(v[i], v[i-1]) == 0){
            ocorrencia++;
            if(ocorrencia > melhor_ocorrencia){
            melhor_ocorrencia = ocorrencia;
            melhor = i;
            }
        }
        else {
            ocorrencia = 1;
        }

    }

    printf("%s %d\n", v[melhor], melhor_ocorrencia);

    return 0;

}