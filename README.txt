Trabalho Prático
Disciplina: Matemática Discreta

Prof: Diego Mello da Silva

solve-cds.c

Integrantes do grupo:
- Mateus Leonardo Teixeira - RA: 0125262
- João Gabriel Campos Amorim de Oliveira - RA: 0123869
- Matheus Gontijo Cunha Alves da Silva - RA: 0123761
- Vitor Emanuel Melo Rabelo - RA: 0126220
- Sérgio Otávio Gonçalves Dos Santos - RA: 0124067

Ambientação: Linux Mint/Windows 10/11, GCC, Graphviz
Data: 07/12/2026


Comando de compilação: 

gcc solve-cds.c -o solve-cds.bin -lm

./solve-cds.bin distance.dat <limite-de-alcance> <arquivo-saida.dot>


Alguns exemplos de execução:

./solve-cds.bin distance.dat 120 arquivo-saida.dot

120:

Solucao CDS:
=========== ====
Total de nos (n): 381
Limite de alcance (L): 120.00 m
Total de arcos de G_L: 1482
Grafo de alcance conexo: SIM
Total de nos mesh encontrados (Dc): 88

Locais da mina que devem receber dispositivo mesh:
RAMP_W_L0
RAMP_W_L0_P3
RAMP_W_L1
...
...
...

MD_E_L4_X250
ES.P202
ES.P211


./solve-cds.bin distance.dat 30 arquivo-saida.dot

30:

Solucao CDS:
=========== ====
Total de nos (n): 381
Limite de alcance (L): 30.00 m
Total de arcos de G_L: 101

Grafo de alcance conexo: NAO

Execucao encerrada: nao ha cobertura conexa para o limite informado.


Comando para gerar a visualização do PDF com o graphViz:

dot -Tpdf <arquivo-saida.dot> -o <nome-do-arquivo-de-saida.pdf>

Estrutura do código:

lerArquivo: Função responsável por abrir e ler o arquivo de entrada e armazenar na memoria.
construirGrafo: Função responsável por construir a matriz de adjacência.

Algoritmo 1 Heurística Construtiva de Guha e Khuller (1998):

escolherSemente: Procura em qual local da mina tem o maior número de conexões diretas com outros Locais.
inicializarHeuristica: Prepara a heurística e instala o primeiro equipamento mesh iniciando o ponto de partida.
escolherProximoVertice: Função responsável por decidir qual o melhor próximo local para instalar um dispositivo mesh.
executarHeuristica: Função principal que cordena o crescimento continuo dos mesh passo a passo até que toda a mina esteja coberta.

Algoritmo 2 Verificação de Conexidade por Fecho Transitivo:

verificarConectividade: Função responsável por verificar se o grafo é conexo ou não.

gerarArquivoDOT: Traduz o grafo de alcance e o resultado da heuristica para a linguagem dot, criando um arquivo de texto que o graphviz transforma em imagem.

main: Parte principal responsável por verificar a quantidade de parâmetros com argc converte o limite de alcance,
      gerencia a alocação das matrizes principais e chama as funções para fazer os cálculos da mina,
      e por fim gera a impressão do relatório final.


Seção de testes de erros:

1: Quantidade incorreta de argumentos: 
./solve-cds.bin distance.dat 60.0

Saída: Uso: ./solve-cds.bin <arquivo-distancias> <limite-alcance> <arquivo-saida.dot>

2: Limite de alcance nulo ou negativo: (0, -..., "" "60avascae12")

Saída: "Limite de alcance invalido!"

3: limite de alcance com estouro numérico ou não finito: (Nan, inf, qualquer número com mais de 309 digitos)

Saída: "Limite de alcance invalido!"

4: Arquivo de distância inexistente:

./solve-cds.bin distane.dat 50 arquivo-saida.dot

Saída: "Erro ao abrir o arquivo!"

5: Arquivo vazio ou primeira linha não númerica:

Saída: "Erro ao ler a quantidade de vertices!"

6: Quantidade de vértices fora do intervalo permitido: 0 <= 500 ou n > 500

Saída: "Quantidade de vertices invalida!"

7: Lista de vértices incompleta ou índices fora da sequência esperada: (0, 1, 2 ...) 

Saída: "Erro ao ler os vertices!" ou "Indice de vertice invalido!".

8: Matriz de distâncias incompleta ou com valores negativos ou não númericos:

Saída: "Erro ao ler a matriz de distancias!" ou "Distancia invalida no arquivo!".

9: Diagonal principal diferente de zero ou matriz assímetrica:

Saída: "Diagonal da matriz invalida!" ou "Matriz de distancias nao e simetrica!".

10: Alcance insuficiente para cobrir toda a mina de forma contínua:

/solve-cds.bin distance.dat 30.0 saida.dot

Saída: "Grafo de alcance conexo: NAO" e não gera arquivo dot.

11: Caminho inválido ou diretório sem permissão de escrita para o arquivo .dot:

Saída: "Erro ao gerar o arquivo DOT!".