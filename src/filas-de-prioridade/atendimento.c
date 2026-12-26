#include <stdio.h>
#include <stdlib.h>
#include <string.h>
enum {
    VERDE=0,
    LARANJA,
    VERMELHO
};

typedef struct paciente_t{
    int classificacao;
    int tempo;
    int ayla;
} paciente_t;

void le_paciente(paciente_t* paciente){
    int hh,mm;
    char cor[12];
    scanf("%d:%d %s",&hh,&mm,cor);
    paciente->tempo = hh*60 + mm;
    if(strcmp(cor,"verde")==0){
        paciente->classificacao = VERDE;
    }
    else if(strcmp(cor,"laranja")==0){
        paciente->classificacao = LARANJA;
    }
    else{
        paciente->classificacao = VERMELHO;
    }
}

int cmp(const void* a,const void* b){
    const paciente_t* p1 = a;
    const paciente_t* p2 = b;
    return p1->tempo - p2->tempo;
}

void solve(paciente_t* pacientes, int n,int t){
    qsort(pacientes,n,sizeof(paciente_t),cmp);
    paciente_t filas[n][3];
    int pos_atual[3] = {0};
    int tam_filas[3] = {0};
    for(int i=0;i<n;i++){
        for(int cor=VERDE; cor<=VERMELHO;cor++){
            if(pacientes[i].classificacao == cor){
                filas[tam_filas[cor]][cor] = pacientes[i];
                tam_filas[cor]++;
          //      printf("Inserindo paciente %d %d %d na fila %d %d\n",pacientes[i].tempo,
           ///         pacientes[i].classificacao,
             //       pacientes[i].ayla,cor,tam_filas[cor]);
            }
        }
    }
    int tempo_atual = 0;
    int atendidos = 0;
    while(atendidos < n){
        int menor_tempo = 24*60;
        for(int cor=VERDE;cor<=VERMELHO;cor++){
            if(pos_atual[cor] < tam_filas[cor]){
                if(menor_tempo > filas[pos_atual[cor]][cor].tempo){
                    menor_tempo = filas[pos_atual[cor]][cor].tempo;
                }
            }
        }
        if(tempo_atual < menor_tempo){
            tempo_atual = menor_tempo;
            continue;
        }
        paciente_t proximo_paciente;
        for(int cor=VERMELHO;cor>=VERDE;cor--){
            if(pos_atual[cor] < tam_filas[cor] &&  
                tempo_atual >= filas[pos_atual[cor]][cor].tempo ){
                proximo_paciente = filas[pos_atual[cor]++][cor];
                break;
            }
        }
        ///printf("Processando paciente %d %d %d\n",proximo_paciente.tempo,proximo_paciente.classificacao,proximo_paciente.ayla);
        if(proximo_paciente.ayla == 1){
            printf("%d\n",tempo_atual-proximo_paciente.tempo);
            break;
        }
        else{
            tempo_atual+=t;
        }
        atendidos++;
    }

}

int main(void){
    int n,t;
    scanf("%d %d",&n,&t);
    paciente_t pacientes[n+1];
    for(int i=0;i<=n;i++){
        le_paciente(&pacientes[i]);
        pacientes[i].ayla = 0;
    }
    pacientes[n].ayla = 1;
    solve(pacientes,n+1,t);
    return 0;
}