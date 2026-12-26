#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static void merge(char v[][11], char v1[][11], char v2[][11], size_t size){

    size_t size_v1 = size / 2;
    size_t size_v2 = size - size_v1;
    size_t i = 0;
    size_t j = 0;
    size_t k = 0;

    for(i=0; j<size_v1 && k<size_v2; i++){

        if(strlen(v1[j]) <= strlen(v2[k])){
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


void merge_sort(char v[][11], size_t size){
    int meio;

    if (size>1){
        meio = size/2;

        char (*v1)[11] = malloc(sizeof(*v1) * meio);
        char (*v2)[11] = malloc(sizeof(*v2) * (size - meio));

        int i;
        for(i=0; i<meio; i++){
            strcpy(v1[i], v[i]);
        }
        
        for(i=meio; i<size; i++){
            strcpy(v2[i - meio], v[i]);
        }
        
        merge_sort(v1, meio);
        merge_sort(v2, size - meio);

        merge(v, v1, v2, size);

        free(v1);
        free(v2);
    }
}



int main(){

    int tamanho;
    scanf("%d", &tamanho);

    char v[tamanho][11];

    for(int i=0; i<tamanho; i++){
        scanf("%s", v[i]);   
     }

     merge_sort(v, tamanho);

     for(int i=0; i<tamanho; i++){
        printf("%s\n", v[i]);
     }

return 0;

}