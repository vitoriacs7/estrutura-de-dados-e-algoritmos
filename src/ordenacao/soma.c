#include <stdio.h>
#include <stdlib.h>

typedef struct {
    long long valor;
    int pos;
} Item;

void merge(Item *v, Item *v1, Item *v2, size_t size){
    size_t size_v1 = size/2;
    size_t size_v2 = size - size_v1;
    size_t i = 0, j = 0, k = 0;

    while (j < size_v1 && k < size_v2) {
        if (v1[j].valor <= v2[k].valor) {
            v[i++] = v1[j++];
        } else {
            v[i++] = v2[k++];
        }
    }
    while (j < size_v1) v[i++] = v1[j++];
    while (k < size_v2) v[i++] = v2[k++];
}

void merge_sort(Item *v, size_t size){
    if (size > 1) {
        size_t meio = size/2;
        Item *v1 = malloc(sizeof(Item) * meio);
        Item *v2 = malloc(sizeof(Item) * (size - meio));

        for (size_t i = 0; i < meio; i++) v1[i] = v[i];
        for (size_t i = meio; i < size; i++) v2[i-meio] = v[i];

        merge_sort(v1, meio);
        merge_sort(v2, size - meio);
        merge(v, v1, v2, size);

        free(v1);
        free(v2);
    }
}

int busca_binaria(Item *v, int n, long long alvo){
    int l = 0, r = n - 1;
    while (l <= r) {
        int m = (l + r) / 2;
        if (v[m].valor == alvo) return m;
        if (v[m].valor < alvo) l = m + 1;
        else r = m - 1;
    }
    return -1;
}

int main(){
    int n;
    long long C;
    scanf("%d %lld", &n, &C);

    Item *v = malloc(n * sizeof(Item));
    for (int i = 0; i < n; i++) {
        scanf("%lld", &v[i].valor);
        v[i].pos = i + 1; 
    }

    merge_sort(v, n);

    for (int i = 0; i < n; i++) {
        long long complemento = C - v[i].valor;
        int idx = busca_binaria(v, n, complemento);
        if (idx != -1 && idx != i) {
            printf("%d %d", v[i].pos, v[idx].pos);
            free(v);
            return 0;
        }
    }

    printf("-1");
    free(v);
    return 0;
}
