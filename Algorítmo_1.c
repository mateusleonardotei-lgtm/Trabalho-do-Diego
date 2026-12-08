// Algoritmo 1 - Heurística de Guha and Khuller 

#include<stdio.h>
#include<stdlib.h>

//variáveis universais  
int estados[381], conexoes[381][381];
char nomes[381][100];

int main(){
    int idx, total_nos;
    float alcance;
    printf("Digite o alcance do pacote de rede escolhido:\n");
    scanf("%f", &alcance);

    //programa para ler o arquivo e conseguir dele a matriz de conexões entre os nós
    FILE *arq = fopen("distance.dat","r");
    if(arq == NULL){

        //retorna isto caso não encontre o arquivo
        printf("Nao foi possivel encontrar o arquivo");
        return 1;
    }
    int n = 381;
    fscanf(arq, "%d", &total_nos);
    for(int i = 0; i < n; i++){
        fscanf(arq, "%d %99s", &idx, nomes[i]);
    }

    for(int i = 0; i < n; i++){
        estados[i] = 0;
    }

    //De acordo com a distância calcula o estado de cada nó (0.offline, 1.conectado na borda e 2.aparelho instalado)
    float dist;
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            fscanf(arq, "%f", &dist);
            if(dist > alcance){
                conexoes[i][j] = 0;
            }
            else{
                conexoes[i][j] = 1;
            }
            if(i == j){
                conexoes[i][i] = 1;
            }
        }
    }

    int nao_cobertos = n;

    //Loop que vai rodar enquanto houver nós que não estão conectados à rede
    while(nao_cobertos > 0){
        int melhor_no = -1, ganho_maior = 0;
        for(int i = 0; i < n; i++){
            int ganho1 = 0;

            //Este if faz com que o laço não precise varrer j se já houver aparelho instalado no nó i
            if(estados[i] != 2){
                for(int j = 0; j < n; j++){

                    //Quanto mais conexões desconectadas o nó está ligado maior será seu ganho, descartando nós que já tem um aparelho instalado (2)
                    if(conexoes[i][j] == 1 && estados[j] == 0){
                        ganho1++;
                    }
                }
            }

            //Calcula se o ganho deste nó é maior que o do anterior para analisar o melhor nó para instalar
            if(ganho1 > ganho_maior){
                ganho_maior = ganho1;
                melhor_no = i;
            }
        }

        //Essa parte evita loop infinito caso o sistema não tenha conexões
        if(ganho_maior == 0){
            break;               
        }
        else{

            //Aqui decrementará o nó escolhido para ter aparelho se este antes não era conectado
            if(estados[melhor_no] == 0){
                nao_cobertos--;
            }
            estados[melhor_no] = 2;
        }

        //Esta parte altera as conexoes do melhor nó que ainda forem 0 para 1 e decrementa os nós não cobertos
        for(int j = 0; j < n; j++){
            if(conexoes[melhor_no][j] == 1 && estados[j] == 0){
                estados[j] = 1;
                nao_cobertos--;                
            }            
        }
    }

    if(nao_cobertos > 0){
        printf("Podem haver nos nao cobertos\n");
        printf("%d nos ainda estao descobertos", nao_cobertos);
    }
    else{
        //Parte final que vai mostrar quantos e quais os nós onde serão instalados os aparelhos para cobrir a mina toda
        int instalados = 0;
        printf("Os nos escolhidos para conter este aparelho de rede sao:\n");
        for(int i = 0; i < n; i++){
            if(estados[i] == 2){
                instalados++;
                printf("No %d (%s)\n", i, nomes[i]);
            }
        }
        printf("Foram instalados %d aparelhos no total para cobrir toda a mina\n", instalados);
        }
    fclose(arq);
    return 0;
}
