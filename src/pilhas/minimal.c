#include <stdio.h>
#include <string.h>

int main() {
    char s[100001];
    scanf("%s", s);
    int n = strlen(s);

    char menor_sufixo[100001];
    menor_sufixo[n-1] = s[n-1];
    for (int i = n-2; i >= 0; i--) {
        if (s[i] < menor_sufixo[i+1]) {
            menor_sufixo[i] = s[i];
        } else {
            menor_sufixo[i] = menor_sufixo[i+1];
    }
}

     char t[100001];
     int topo = -1;
     char u[100001];
     int fim_u = 0;
     int i = 0;

     while (i < n) {
        topo++;
        t[topo] = s[i];
        i++;

        while (topo != -1 && (i == n || t[topo] <= menor_sufixo[i])) {
            u[fim_u++] = t[topo];
            topo--;
        }
     }

     while (topo != -1) {
        u[fim_u++] = t[topo];
        topo--;
     }

     u[fim_u] = '\0';
     printf("%s\n", u);

     return 0;
}