#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <math.h>

#define MAX 500
#define TAM_NOME 50

// Funcao responsavel por abrir e ler o arquivo de entrada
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
    if (fscanf(arquivo, "%d", n) != 1) {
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

        if (fscanf(arquivo, "%d %49s", &indice, nomes[i]) != 2) {
            printf("Erro ao ler os vertices!\n");
            fclose(arquivo);
            return 0;
        }

        // Confere se o indice esta na ordem correta
        if (indice != i) {
            printf("Indice de vertice invalido!\n");
            fclose(arquivo);
            return 0;
        }
    }

    // Le a matriz de distancias
    for (int i = 0; i < *n; i++) {
        for (int j = 0; j < *n; j++) {

            if (fscanf(arquivo, "%lf", &D[i][j]) != 1) {
                printf("Erro ao ler a matriz de distancias!\n");
                fclose(arquivo);
                return 0;
            }

            // Verifica se a distancia e valida
            if (!isfinite(D[i][j]) || D[i][j] < 0) {
                printf("Distancia invalida no arquivo!\n");
                fclose(arquivo);
                return 0;
            }
        }
    }

    fclose(arquivo);

    // Confere se a diagonal principal e zero
    for (int i = 0; i < *n; i++) {
        if (fabs(D[i][i]) > 0.000001) {
            printf("Diagonal da matriz invalida!\n");
            return 0;
        }
    }

    // Confere se a matriz e simetrica
    for (int i = 0; i < *n; i++) {
        for (int j = 0; j < *n; j++) {

            if (fabs(D[i][j] - D[j][i]) > 0.000001) {
                printf("Matriz de distancias nao e simetrica!\n");
                return 0;
            }
        }
    }

    return 1;
}

int auxiliar(int *N, int A[MAX][MAX]){

    int T[MAX][MAX];
    int mudou;
    for (int i = 0; i < N - 1; i++)
    {
        for (int j = 0; j < N-1; j++)
        {
            T[i][j] = A[i][j];
        }
        
    }
    mudou = 1;

    while (mudou != 1)
    {
        mudou = 0;

        for (int i = 0; i < N-1; i++)
        {
            for (int j = 0; j < N-1; j++)
            {
                if (T[i][j] = 1)
                {
                    for (int k = 0; k < N-1; k++)
                    {
                        if (T[i][j] = 1 && T[i][k] = 0)
                        {
                            T[i][k] = 1;
                            mudou = 1;
                        }
                        
                    }
                    
                }
                
            }
            
        }
        
    }
    
    for (int i = 0; i < N-1; i++)
    {
        for (int j = 0; j < N-1; j++)
        {
            if (i != j && T[i][j] = 0)
            {
                return 1;
            }
            
        }
        
    }
    
    return 0;
}


int main(int argc, char **argv) {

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
    L = strtod(argv[2], &fim);

    // Verifica se o limite informado e valido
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
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {

            if (i != j && D[i][j] < L) {
                A[i][j] = 1;
            } else {
                A[i][j] = 0;
            }
        }
    }

    printf("Matriz de adjacencia construida!\n");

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

    auxiliar(&n, A);

    return 0;
}