#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <math.h>

#define MAX 500
#define TAM_NOME 50

// Funcao responsavel por abrir e ler o arquivo de entrada
// nomeArquivo(string com o nome do arquivo) *n(Ponteiro onde será armazenadas a quantidade de vertices)
// nomes(matriz onde recebe o nome dos locais da mina) D(matriz onde é armazenada a distância em cada local da mina)
int lerArquivo(char nomeArquivo[], int *n,
               char nomes[MAX][TAM_NOME],
               double D[MAX][MAX]) {

    FILE *arquivo;
    int indice;

    // Abre o arquivo para leitura
    arquivo = fopen(nomeArquivo, "r");

    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo!\n");
        return 0;
    }

    // Le a quantidade de vertices
    if (fscanf(arquivo, "%d", n) != 1) { //Tenta ler o primeiro número do arquivo(n = 381)
                                         // e guarda em n, se estiver vazio o arquivo fecha e retorna 0   
        printf("Erro ao ler a quantidade de vertices!\n");
        fclose(arquivo);
        return 0;
    }

    // Verifica se a quantidade de vertices e valida
    if (*n <= 0 || *n > MAX) {
        printf("Quantidade de vertices invalida!\n");
        fclose(arquivo);
        return 0;
    }

    // Le os indices e os nomes dos vertices
    for (int i = 0; i < *n; i++) {
        // Lê o número do indice e o nome do local, como indice = 0 e local = "RAMP_W_L0"
        if (fscanf(arquivo, "%d %49s", &indice, nomes[i]) != 2) {                    
            printf("Erro ao ler os vertices!\n");
            fclose(arquivo);
            return 0;
        }

        // Confere se o indice esta na ordem correta
        // Se estiver fora de ordem o progama acusa e fecha.
        if (indice != i) {
            printf("Indice de vertice invalido!\n");
            fclose(arquivo);
            return 0;
        }
    }

    // Le a matriz de distancias
    for (int i = 0; i < *n; i++) {
        for (int j = 0; j < *n; j++) {
            // Lê as distancias em metros se o arquivo acabar antes, por estar faltando dados
            // ele falha e encerra a leitura.
            if (fscanf(arquivo, "%lf", &D[i][j]) != 1) {
                printf("Erro ao ler a matriz de distancias!\n");
                fclose(arquivo);
                return 0;
            }

            // Verifica se a distancia é valida
            // garantindo que seja um número real valido e maior ou igual a zero e não infinito,
            // caso contrario o programa acusa e fecha.
            if (!isfinite(D[i][j]) || D[i][j] < 0) {
                printf("Distancia invalida no arquivo!\n");
                fclose(arquivo);
                return 0;
            }
        }
    }
    // Se tudo correr bem e tudo já está na memoria, o arquivo é fechado
    fclose(arquivo); 

    // Confere se a diagonal principal e zero
    // por meio do fabs da biblioteca math.h, que retorna o 
    // valor absoluto de um número real, sendo o modulo dele |...| e não se utiliza
    // != 0 pois é impreciso para números decimais em C.
    for (int i = 0; i < *n; i++) {
        if (fabs(D[i][i]) > 0.000001) {
            printf("Diagonal da matriz invalida!\n");
            return 0;
        }
    }

    // Confere se a matriz e simétrica
    // como o grafo da mina é não direcionado, a distância de i até j
    // tem de ser igual a de j até i, se isso não ocorre retorna 0.
    for (int i = 0; i < *n; i++) {
        for (int j = 0; j < *n; j++) {

            if (fabs(D[i][j] - D[j][i]) > 0.000001) {
                printf("Matriz de distancias nao e simetrica!\n");
                return 0;
            }
        }
    }

    return 1; // se tudo ocorrer bem, retorna 1 para o main.
}

// Função que constroi a matriz de adjacencia
// recebe n(a quantidade total de vertices) L(limite de alcance) D(matriz de distancia)
// já prechida e A(onde as conexões serão gravadas) e retorna int pois o total de arcos será gravado 
int construirGrafo(int n, double L, double D[MAX][MAX], int A[MAX][MAX])
{
    int cont = 0; // acumula os arcos
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            // evita que um ponto seja gravado nele mesmo e a distância de i e j é menor que
            // o alcance maximo do equipamento
            if (i != j && D[i][j] < L)
            {
                A[i][j] = 1;
                if(i < j) {
                    cont++; // Contando os arcos de G_L o if irá contar apenas a metade superior
                            // evitando contar duas vezes o mesmo arco
                }
            }
            else
            {
                A[i][j] = 0;
            }
        }
    }
    return cont; //Retorna o total de arcos exatos do grafo
}

int main(int argc, char **argv) {
    // uso de static evita o travamento por estouro de pilha,
    // pois a matriz D é grande e o compilador não consegue alocar na pilha
    static char nomes[MAX][TAM_NOME];
    static double D[MAX][MAX];
    static int A[MAX][MAX];

    int n;
    double L;

    // Verifica a quantidade de argumentos
    if (argc != 4) {
        printf("Uso: ./solve-cds.bin <arquivo-distancias> <limite-alcance> <arquivo-saida.dot>\n");
        return 1;
    }

    // Converte o limite de alcance para double
    char *fim;
    errno = 0;
    L = strtod(argv[2], &fim); // Converte o argumento do argv(uma string) para double.

    // Verifica se o limite informado e valido(Não estourou memoria, se é um número real válido e se é positivo)
    if (argv[2][0] == '\0' || *fim != '\0' ||
        errno == ERANGE || !isfinite(L) || L <= 0) {

        printf("Limite de alcance invalido!\n");
        return 1;
    }

    // Chama a funcao que realiza a leitura do arquivo
    if (!lerArquivo(argv[1], &n, nomes, D)) {
        return 1;
    }

    printf("Arquivo lido com sucesso!\n");
    printf("Quantidade de vertices: %d\n", n);
    printf("Limite de alcance: %.2f\n", L);

    // Constroi a matriz de adjacencia
   int totaldeArcos = construirGrafo(n, L, D, A);

    printf("Matriz de adjacencia construida!\n");
    printf("Quantidade de arcos no grafo G_L: %d\n", totaldeArcos);


    //**********************************************
    //LEMBRAR DE APAGAR OS PRINTFS DAQUI DE BAIXO!!! Ass: Mateus 
    //**********************************************


    // Mostra os cinco primeiros vertices
    for (int i = 0; i < 5 && i < n; i++) {
        printf("Vertice %d: %s\n", i, nomes[i]);
    }

    // Mostra um pequeno trecho da matriz A
    printf("\nPrimeiros elementos da matriz A:\n");

    for (int i = 0; i < 5 && i < n; i++) {
        for (int j = 0; j < 5 && j < n; j++) {
            printf("%d ", A[i][j]);
        }
        printf("\n");
    }

    return 0;
}