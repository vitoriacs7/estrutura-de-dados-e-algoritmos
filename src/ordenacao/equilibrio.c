#include <stdio.h>
#include <stdlib.h>

static void merge(int *v, int *v1, int *v2, size_t size){

    size_t size_v1 = size/2;
    size_t size_v2 = size - size_v1;
    size_t i = 0;
    size_t j = 0;
    size_t k = 0;

    for(i=0; j<size_v1 && k<size_v2; i++){
         
        if(v1[j] < v2[k]){
            v[i] = v1[j++];
        }
        else {
            v[i] = v2[k++];
        }
    }

    while (j<size_v1){
        v[i++] = v1[j++];
    }

    while (k<size_v2){
        v[i++] = v2[k++];
    }
}

void merge_sort(int *v, size_t size){

    size_t meio;

    if (size > 1){
        meio = size/2;

        int *v1 = malloc(sizeof(int) * meio);
        int *v2 = malloc(sizeof(int) * (size - meio));

        for(int i=0; i<meio; i++){
            v1[i] = v[i];
        }

        for(int i=meio; i<size; i++){
            v2[i-meio] = v[i];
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

    int *v = malloc(sizeof(int) * n);

    for(int i=0; i<n; i++){
        scanf("%d", &v[i]);
    }
    
    for(int i = 0; i < n; i++){
        if(v[i] < 0)
            v[i] = -v[i];
    }

    merge_sort(v, n);

    int ok = 1;

    for(int i = 0; i < n-1; i++){
        if(v[i] != 0 && v[i+1] % v[i] != 0){
            ok = 0;
            break;
        }
    }

    if(ok)
        printf("Sim\n");
    else
        printf("Nao\n");

    free(v);
    return 0;
}