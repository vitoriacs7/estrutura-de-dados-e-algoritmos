#include <stdio.h>
#include <stdlib.h>

long long busca_binaria(long long *v, int n, long long m){

    int l = 1;
    int r = v[0];
    int resposta = 0;

    for(int i=1; i<n; i++){
        if(v[i] > r){
            r = v[i];
        }
    }

    while(l<=r){
        long long meio = l + (r-l)/2;
        long long total = 0;

        for(int i=0; i<n; i++){
            total += v[i]/meio;
            if(total >= m){
                break;
            }
        }

        if(total >= m){
            resposta = meio;
            l = meio + 1;
        }
        else {
            r = meio - 1;
        }
    }

    return resposta;

}

int main(){

    int n;
    long long m;

    scanf("%d %lld", &n, &m);

    long long *v = malloc(sizeof(long long) * n);

    for(int i=0; i<n; i++){
        scanf("%lld", &v[i]);
    }

    long long resposta = busca_binaria(v, n, m);

    printf("%lld", resposta);

    return 0;
}