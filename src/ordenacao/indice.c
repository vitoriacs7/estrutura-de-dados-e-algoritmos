#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char nome[31];
    int publicacoes;
    int *citacoes;
    int indice_h;
} Autor;

static void merge(Autor *autores, Autor *v1, Autor *v2, size_t size){

    size_t size_v1 = size/2;
    size_t size_v2 = size - size_v1;
    size_t i = 0;
    size_t j = 0;
    size_t k = 0;

    for(i=0; j<size_v1 && k<size_v2; i++){

        if(v1[j].indice_h > v2[k].indice_h || (v1[j].indice_h == v2[k].indice_h && strcmp(v1[j].nome, v2[k].nome)<0)){
            autores[i] = v1[j++];
        }
        else {
            autores[i] = v2[k++];
        }
    }

    while(j < size_v1){
        autores[i++] = v1[j++];
    }

    while(k < size_v2){
        autores[i++] = v2[k++];
    }
}

void merge_sort(Autor autores[], size_t size){

    size_t meio;

    if(size > 1){
        meio = size/2;

        Autor *v1 = malloc(sizeof(Autor) * meio);
        Autor *v2 = malloc(sizeof(Autor) * (size - meio));

        for(int i=0; i<meio; i++){
            v1[i] = autores[i];
        }

        for(int i=meio; i<size; i++){
            v2[i-meio] = autores[i];
        }
    

    merge_sort(v1, meio);
    merge_sort(v2, size-meio);
    merge(autores, v1, v2, size);

    free(v1);
    free(v2);

   }
}

static void merge_int(int *v, int *v1, int *v2, size_t size){

    size_t size_v1 = size/2;
    size_t size_v2 = size - size_v1;
    size_t i = 0;
    size_t j = 0;
    size_t k = 0;

    for(i=0; j<size_v1 && k<size_v2; i++){

        if(v1[j] > v2[k]){
            v[i] = v1[j++];
        }
        else {
            v[i] = v2[k++];
        }
    }

    while(j<size_v1){
            v[i++] = v1[j++];
    }

    while(k<size_v2){
            v[i++] = v2[k++];
    }
    
}

void merge_sort_int(int *v, size_t size){

    size_t meio;

    if(size > 1){
        meio = size/2;

        int *v1 = malloc(sizeof(int) * meio);
        int *v2 = malloc(sizeof(int) * (size-meio));

        for(int i=0; i<meio; i++){
            v1[i] = v[i];
        }

        for(int i=meio; i<size; i++){
            v2[i-meio] = v[i];
        }
       
    merge_sort_int(v1, meio);
    merge_sort_int(v2, size-meio);
    merge_int(v, v1, v2, size);

    free(v1);
    free(v2);

    }
} 


int main (){
    int n;
    scanf("%d", &n);

    Autor autores[n];

    for(int i=0; i<n; i++){
        scanf("%s %d", autores[i].nome, &autores[i].publicacoes);

        autores[i].citacoes = malloc(autores[i].publicacoes * sizeof(int));
        int j = 0;
        while(j<autores[i].publicacoes){
            scanf("%d", &autores[i].citacoes[j++]);
        }

        merge_sort_int(autores[i].citacoes, autores[i].publicacoes);

        int h = 0;

        for(int hs=0; hs<autores[i].publicacoes; hs++){
            if(autores[i].citacoes[hs] >= hs+1){
                h = hs + 1;
            } 
            else {
                break;
            }
        }

        autores[i].indice_h = h;

        }

        merge_sort(autores, n);

        for(int i = 0; i < n; i++){
          printf("%s %d\n", autores[i].nome, autores[i].indice_h);
        }

    return 0;
}
