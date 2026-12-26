#include <stdio.h>
#include <stdlib.h>

int compare(int a, int b, int m){

    if (a%m != b%m)
        return (a%m) < (b%m);
    
    if (a%2 == 0 && b%2 != 0)
        return 0;

    if (a%2 != 0 && b%2 == 0) 
        return 1;

    if (a%2 == 0 && b%2 == 0)
        return a < b;

    if(a%2 != 0 && b%2 !=0 )
        return a > b;

}

void merge(int *v, int *v1, int *v2, size_t size, int m){

    size_t size_v1 = size/2;
    size_t size_v2 = size - size_v1;
    size_t i = 0;
    size_t j = 0;
    size_t k = 0;

    for(i=0; j<size_v1 && k<size_v2; i++){
        
        if(compare(v1[j], v2[k], m)){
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

void merge_sort(int *v, size_t size, int m){

    size_t meio;

    if(size > 1){
        meio = size/2;

        int *v1 = malloc(sizeof(int) * meio);
        int *v2 = malloc(sizeof(int) * (size - meio));

        for(int i=0; i<meio; i++){
            v1[i] = v[i];
        }

        for(int i=meio; i<size; i++){
            v2[i-meio] = v[i];
        }

        merge_sort(v1, meio, m);
        merge_sort(v2, size-meio, m); 
        merge(v, v1, v2, size, m);

        free(v1);
        free(v2);

        }
    }

    int main(){

        int n, m;
        scanf("%d %d", &n, &m);

        int *v = malloc(sizeof(int) * n);

        for(int i=0; i<n; i++){
            scanf("%d", &v[i]);
        }

        merge_sort(v, n, m);

        for(int i=0; i<n; i++){
            printf("%d\n", v[i]);
        }

        return 0;

    }