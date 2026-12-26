#include <stdio.h>
#include <stdlib.h>

static void merge(int *v, int *met1, int *met2, size_t size){

    size_t size_met1 = size/2;
    size_t size_met2 = size - size_met1;
    size_t i = 0;
    size_t j = 0;
    size_t k = 0;

    for(i=0; j<size_met1 && k<size_met2; i++){

        if(met1[j] <= met2[k]){
            v[i] = met1[j++];
        } 
        else {
            v[i] = met2[k++];
        }
    }

    while (j < size_met1){
        v[i++] = met1[j++];
    }

    while (k < size_met2){
        v[i++] = met2[k++];
    }
}

void merge_sort(int *v, size_t size){

    size_t meio;

    if(size > 1){
        meio = size/2;

    int *met1 = malloc(sizeof(int) * meio);
    int *met2 = malloc(sizeof(int) * (size - meio));

    int i;

    for(i=0; i<meio; i++){
        met1[i] = v[i];
    }

    for(i=meio; i<size; i++){
        met2[i-meio] = v[i];
    }

    merge_sort(met1, meio);
    merge_sort(met2, size - meio);
    merge(v, met1, met2, size);

    free(met1);
    free(met2);
    } 
}

int main(){

    int n;
    scanf("%d", &n);

    int chegadas[n];
    int saidas[n];

    int h1, m1, s1;
    int h2, m2, s2;

    for(int i=0; i<n; i++){
        scanf("%d:%d:%d %d:%d:%d", &h1, &m1, &s1, &h2, &m2, &s2);

        chegadas[i] = h1*3600 + m1*60 + s1;
        saidas[i] = h2*3600 + m2*60 + s2;
         
    }

    merge_sort(chegadas, n);
    merge_sort(saidas, n);

    int clientes = 0;
    int maxCadeiras = 0;
    int i = 0;
    int j = 0;

    while(i<n && j<n){
   
      if(chegadas[i] <= saidas[j]){
          clientes++;
             if(clientes > maxCadeiras){
                maxCadeiras = clientes;
                }
            i++;
        } 
      else {   
          clientes--;
          j++;

        }
        
    }

    printf("%d\n", maxCadeiras);

    return 0; 

}

