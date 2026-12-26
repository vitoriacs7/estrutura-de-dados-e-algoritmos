#include <stdio.h>
#include <stdlib.h>

void merge(long long *v, long long *v1, long long *v2, size_t size) {
    size_t size_v1 = size / 2;
    size_t size_v2 = size - size_v1;

    size_t i = 0, j = 0, k = 0;

    while (j < size_v1 && k < size_v2) {
        if (v1[j] <= v2[k])
            v[i++] = v1[j++];
        else
            v[i++] = v2[k++];
    }

    while (j < size_v1)
        v[i++] = v1[j++];

    while (k < size_v2)
        v[i++] = v2[k++];
}

void merge_sort(long long *v, size_t size) {
    if (size <= 1) return;

    size_t meio = size / 2;

    long long *v1 = malloc(sizeof(long long) * meio);
    long long *v2 = malloc(sizeof(long long) * (size - meio));

    for (int i = 0; i < meio; i++)
        v1[i] = v[i];

    for (int i = meio; i < size; i++)
        v2[i - meio] = v[i];

    merge_sort(v1, meio);
    merge_sort(v2, size - meio);

    merge(v, v1, v2, size);

    free(v1);
    free(v2);
}

int primeira_ocorrencia(long long *v, int n, long long x){

    int l = 0;
    int r = n - 1;

    int resposta = -1;

    while(l <= r){
        int meio = l + (r - l)/2;

        if(v[meio] == x){
            resposta = meio;
            r = meio - 1;
        }

        else if(v[meio] > x){
            r = meio - 1;
        }
        else {
            l = meio + 1;
        }
    }

    return resposta;
}


int ultima_ocorrencia(long long *v, int n, long long x){
   
    int l = 0;
    int r = n - 1;
    int resposta = -1;

    while (l <= r){
        int meio = l + (r - l)/2;

        if (v[meio] == x){
            resposta = meio;
            l = meio + 1;
        }

        else if (v[meio] > x){
            r = meio - 1;
        } 
        else {
            l = meio + 1;
        }
    }

    return resposta;
}


int main(){

    int n, q;
    scanf("%d %d", &n, &q);

    long long v[n];

    for(int i=0; i<n; i++){
        scanf("%lld", &v[i]);
    }

    long long p[q];

    for(int i=0; i<q; i++){
        scanf("%lld", &p[i]);
    }

    merge_sort(v, n);

    for(int i=0; i<q; i++){

        long long x = p[i];

        int L = primeira_ocorrencia(v, n, x);
        int R = ultima_ocorrencia(v, n, x);

        if(L == -1){
            printf("-1\n");
        }
        else {
            printf("%d %d\n", L+1, R+1);
        }
    }

    return 0;

}
