/*solve-cds.c

Integrantes do grupo:
- Mateus Leonardo Teixeira - RA: 0125262
- João Gabriel Campos Amorim de Oliveira - RA: 0123869
- Matheus Gontijo Cunha Alves da Silva - RA: 0123761
- Vitor Emanuel Melo Rabelo - RA: 0126220
- Sérgio Otávio Gonçalves Dos Santos - RA: 0124067

Comando de compilação: gcc solve-cds.c -o solve-cds.bin -lm
./solve-cds.bin distance.dat (L) saida.dot

Ambientação: Linux Mint/Windows 10/11, GCC, Graphviz
Data: 07/12/2026

Esse código foi criado com o objetivo de gerar e calcular um grafo
para saber onde colocar o dispositivo mesh.*/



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
// recebe n(a quantidade total de vertices), L(limite de alcance), D(matriz de distancia)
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


 //Escolhe a semente inicial da heurística.
 //A semente será o vértice de maior grau do grafo.
 //Em caso de empate, será escolhido o vértice de menor índice.
  
int escolherSemente(int n, int A[MAX][MAX]) {
    int semente = 0;
    int maiorGrau = -1;

    // Percorre todos os vértices para encontrar aquele com maior grau.
    for (int i = 0; i < n; i++) {
        int grau = 0;

        // Calcula o grau do vértice contando suas conexões.
        for (int j = 0; j < n; j++) {
            grau += A[i][j];
        }

        // Atualiza a semente somente se encontrar um grau maior.
        // O operador > mantém o menor índice em caso de empate.
        if (grau > maiorGrau) {
            maiorGrau = grau;
            semente = i;
        }
    }

    // Retorna o índice do vértice escolhido como semente.
    return semente;
}


 //Inicializa os estados dos vértices e realiza a primeira etapa
 //da heurística, adicionando a semente ao conjunto CDS.
 //A semente e seus vizinhos são considerados cobertos.

void inicializarHeuristica(int n, int A[MAX][MAX], int estado[MAX], int *nao_cobertos) {

    // Inicializa todos os vértices como não cobertos.
    for (int i = 0; i < n; i++) {
        estado[i] = 0;
    }

    // Inicializa a quantidade de vértices ainda não cobertos.
    *nao_cobertos = n;

    // Escolhe o vértice de maior grau para ser a semente.
    int semente = escolherSemente(n, A);

    // Adiciona a semente ao conjunto dominante conectado.
    estado[semente] = 2;
    (*nao_cobertos)--;

    // Marca os vizinhos da semente como cobertos.
    for (int j = 0; j < n; j++) {
        if (A[semente][j] == 1 && estado[j] == 0) {
            estado[j] = 1;
            (*nao_cobertos)--;
        }
    }
}


 //Escolhe o próximo vértice a ser adicionado ao conjunto CDS.
 //São considerados apenas os vértices da fronteira (estado 1).
 //O vértice escolhido será aquele que possuir o maior ganho.
 //Em caso de empate, será escolhido o vértice de menor índice.
int escolherProximoVertice(int n, int A[MAX][MAX], int estado[MAX]) {
    int melhorNo = -1;
    int maiorGanho = -1;

    // Percorre todos os vértices do grafo.
    for (int i = 0; i < n; i++) {

        // Considera somente os vértices que pertencem à fronteira.
        if (estado[i] == 1) {
            int ganho = 0;

            // Conta quantos vizinhos do vértice ainda não estão cobertos.
            for (int j = 0; j < n; j++) {
                if (A[i][j] == 1 && estado[j] == 0) {
                    ganho++;
                }
            }

            // Atualiza o melhor vértice caso encontre um ganho maior.
            // O operador > mantém o menor índice em caso de empate.
            if (ganho > maiorGanho) {
                maiorGanho = ganho;
                melhorNo = i;
            }
        }
    }

    // Retorna o índice do vértice escolhido ou -1 se não houver ganho.
    return melhorNo;
}


 //Executa a heurística de Guha e Khuller.
 //Enquanto existirem vértices não cobertos, escolhe um vértice
 //da fronteira, adiciona-o ao CDS e atualiza os estados dos vizinhos.

int executarHeuristica(int n, int A[MAX][MAX], int estado[MAX], int *nao_cobertos) {

    // Continua enquanto houver vértices não cobertos.
    while (*nao_cobertos > 0) {

        // Escolhe o vértice da fronteira com maior ganho.
        int melhorNo = escolherProximoVertice(n, A, estado);

        // Verifica se foi possível encontrar um vértice válido.
        if (melhorNo == -1) {
            return -1;
        }

        // Adiciona o vértice escolhido ao conjunto CDS.
        // Ele já estava coberto, portanto não decrementamos nao_cobertos.
        estado[melhorNo] = 2;

        // Atualiza os estados dos vizinhos ainda não cobertos.
        for (int j = 0; j < n; j++) {
            if (A[melhorNo][j] == 1 && estado[j] == 0) {
                estado[j] = 1;
                (*nao_cobertos)--;
            }
        }
    }

    // Retorna a quantidade de vértices que fazem parte do CDS.
    int totalCDS = 0;

    for (int i = 0; i < n; i++) {
        if (estado[i] == 2) {
            totalCDS++;
        }
    }

    return totalCDS;
}


// Verifica se o grafo é conexo.
// N é o número de vértices do grafo e A é a matriz de adjacência original.
 int verificarConectividade(int N, int A[MAX][MAX]){

    // copia T em static para não alterar a original
    static int T[MAX][MAX];
    int mudou; //flag

    //Copiando A para a matriz T
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            T[i][j] = A[i][j];
        }
        
    }
    mudou = 1;

    while (mudou == 1)
    {
        mudou = 0; // zera ele novamente para assusir que não encontrou mais nada

        // três laços aninhados usando a lei de transitividade se i alcança
        // j e j alcança k logo i tem de alcançar k.
        for (int i = 0; i < N; i++)
        {
            for (int j = 0; j < N; j++)
            {
                //procura um lanço intermediario que seja alcançado por i
                if (T[i][j] == 1)
                {
                    for (int k = 0; k < N; k++)
                    {
                        //verifica se existe j indo para k = 1, e se i para k for 0
                        //então i para k se torna 1 sendo transitivo, mudou vira 1
                        //e o while continua pois teve alteração
                        if (T[j][k] == 1 && T[i][k] == 0)
                        {
                            T[i][k] = 1;
                            mudou = 1;
                        }
                        
                    }
                    
                }
                
            }
            
        }
        
    }
    
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            // verifica se existe algum par de pontos diferentes (verifica se o bloco
            // esta quebrado em partes isoladas) se isso ocorrer retorna a função sendo 0
            if (i != j && T[i][j] == 0)
            {
                return 0;
            }
            
        }
        
    }
    
    return 1; // se não encontrar nenhum 0 fora da diagonal principal retorna 1 sendo conexo
}


// Gera um arquivo DOT para representar o grafo de alcance e a solucao CDS.
int gerarArquivoDOT(char nomeArquivo[], int n, char nomes[MAX][TAM_NOME], int A[MAX][MAX], int estado[MAX]) {
    // Abre o arquivo DOT para escrita.
    FILE *arquivo = fopen(nomeArquivo, "w");

    // Verifica se o arquivo foi aberto corretamente.
    if (arquivo == NULL) {
        return 0;
    }

    // Escreve o inicio da estrutura do grafo nao direcionado.
    fprintf(arquivo, "graph cds {\n");

    // Define o formato visual padrao dos vertices.
    fprintf(arquivo, "    node [shape=box, style=filled];\n");

    // Percorre todos os vertices do grafo.
    for (int i = 0; i < n; i++) {

        // Destaca em vermelho os vertices pertencentes ao CDS.
        if (estado[i] == 2) {
            fprintf(arquivo, "    %d [label=\"%s\", fillcolor=red, fontcolor=white];\n", i, nomes[i]);
        } else {
            // Mantem os demais vertices com preenchimento branco.
            fprintf(arquivo, "    %d [label=\"%s\", fillcolor=white];\n", i, nomes[i]);
        }
    }

    // Percorre a matriz para escrever cada aresta apenas uma vez.
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {

            // Adiciona a aresta quando existe conexao entre os vertices.
            if (A[i][j] == 1) {
                fprintf(arquivo, "    %d -- %d;\n", i, j);
            }
        }
    }

    // Finaliza a estrutura do grafo e fecha o arquivo.
    fprintf(arquivo, "}\n");
    fclose(arquivo);

    return 1;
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

    // Constroi a matriz de adjacencia
   int totaldeArcos = construirGrafo(n, L, D, A);


    // Exibe o relatorio final da solucao CDS.
    printf("\nSolucao CDS:\n");
    printf("=========== ====\n");

    // Exibe as informacoes gerais do grafo.
    printf("Total de nos (n): %d\n", n);
    printf("Limite de alcance (L): %.2f m\n", L);
    printf("Total de arcos de G_L: %d\n", totaldeArcos);
     // Verifica se o grafo de alcance e conexo.
    if (!verificarConectividade(n, A)) {
        printf("\nGrafo de alcance conexo: NAO\n");
        printf("\nExecucao encerrada: nao ha cobertura conexa para o limite informado.\n");
        return 0;
    }

    printf("Grafo de alcance conexo: SIM\n");

     // Declara o vetor que armazena o estado de cada vertice.
    static int estado[MAX];

    // Armazena a quantidade de vertices que ainda nao foram cobertos.
    int nao_cobertos;

    // Inicializa os estados e realiza a cobertura inicial pela semente.
    inicializarHeuristica(n, A, estado, &nao_cobertos);

    // Executa a heuristica construtiva para encontrar o conjunto CDS.
    int totalCDS = executarHeuristica(n, A, estado, &nao_cobertos);

    // Verifica se a heuristica conseguiu cobrir todos os vertices.
    if (totalCDS == -1) {
        printf("Erro ao executar a heuristica CDS!\n");
        return 1;
    }

    // Exibe a quantidade de vertices selecionados pela heuristica.
    printf("Total de nos mesh encontrados (Dc): %d\n", totalCDS);

    // Lista os nomes dos vertices selecionados para o CDS.
    printf("\nLocais da mina que devem receber dispositivo mesh:\n");

    for (int i = 0; i < n; i++) {
        if (estado[i] == 2) {
            printf("%s\n", nomes[i]);
        }
    }

    // Gera o arquivo DOT com a representacao do grafo e do CDS.
    if (!gerarArquivoDOT(argv[3], n, nomes, A, estado)) {
        printf("Erro ao gerar o arquivo DOT!\n");
        return 1;
    }

    return 0;
}
