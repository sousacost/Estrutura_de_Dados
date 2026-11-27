# Biblioteca de Manipulação de Grafos em C++

Projeto desenvolvido em C++17 para implementar uma biblioteca reutilizável de manipulação de grafos não direcionados, com pesos reais nas arestas.

O projeto foi desenvolvido na disciplina de Estrutura de Dados e contempla diferentes representações de grafos, algoritmos de busca e cálculo de caminhos mínimos.

## 1. Objetivos

A biblioteca tem como objetivos:

- Ler grafos a partir de arquivos de texto;
- Representar grafos por lista e matriz de adjacência;
- Armazenar pesos reais (`double`) nas arestas;
- Calcular quantidade de vértices e arestas;
- Calcular grau mínimo, máximo e médio;
- Executar Busca em Largura (BFS);
- Executar o algoritmo de Dijkstra;
- Implementar Dijkstra utilizando vetor e heap mínimo;
- Reconstruir caminhos mínimos;
- Comparar o desempenho das implementações.

## 2. Estrutura do projeto

```text
Estrutura_de_Dados/
├── include/
│   ├── Graph.h
│   ├── MinHeap.h
│   ├── ResearcherNetwork.h
│   └── src/
│       ├── Graph.cpp
│       ├── ResearcherNetwork.cpp
│       ├── main.cpp
│       └── data/
│           ├── grafo_W_1.txt
│           ├── grafo_W_2.txt
│           ├── grafo_W_3.txt
│           ├── grafo_W_4.txt
│           ├── grafo_W_5.txt
│           └── rede_colaboracao.txt
├── estudo_caso.cpp
├── benchmark_dijkstra.cpp
├── teste_dijkstra.cpp
├── verificar_dijkstra.cpp
└── README.md
```

## 3. Representação dos grafos

Os grafos são não direcionados e ponderados.

Cada aresta possui:
- Vértice de origem;
- Vértice de destino;
- Peso real associado à conexão.

A biblioteca oferece duas representações:

### Lista de adjacência

Armazena os vizinhos de cada vértice e os respectivos pesos das arestas.

É especialmente adequada para grafos esparsos, pois armazena as conexões existentes.

### Matriz de adjacência

Armazena as informações de conexão entre pares de vértices.

Seu custo de memória cresce quadraticamente, sendo representado por O(V²).

## 4. Formato dos arquivos de entrada

O arquivo de entrada contém inicialmente a quantidade de vértices. Nas linhas seguintes, são informados os vértices de origem, destino e o peso da aresta.

Exemplo:

```text
5
1 2 2.5
1 3 1.7
2 4 3.0
3 5 1.2
```

Como o grafo é não direcionado, cada conexão é considerada nos dois sentidos.

## 5. Busca em Largura (BFS)

A biblioteca implementa o algoritmo Breadth-First Search (BFS), que percorre os vértices alcançáveis a partir de uma origem.

O algoritmo utiliza uma fila e registra:

- `parent`: vértice pai na árvore de busca;
- `level`: nível do vértice em relação à origem.

A distância calculada pelo BFS corresponde à quantidade de arestas percorridas, e não à soma dos pesos.

Complexidade com lista de adjacência:

O(V + E).

## 6. Algoritmo de Dijkstra

A biblioteca implementa o algoritmo de Dijkstra para calcular caminhos mínimos em grafos com pesos não negativos.

São disponibilizadas duas implementações:

### Dijkstra com vetor

Utiliza uma busca linear para selecionar o próximo vértice de menor distância ainda não processado.

### Dijkstra com heap mínimo

Utiliza uma estrutura de heap mínimo indexado para selecionar eficientemente o vértice de menor distância.

A implementação do heap está no arquivo `MinHeap.h`.

O algoritmo utiliza a operação de relaxamento das arestas para atualizar as menores distâncias encontradas.

Pesos negativos são rejeitados pelo algoritmo.

### Reconstrução dos caminhos

Além das distâncias mínimas, a biblioteca armazena os vértices predecessores, permitindo reconstruir o caminho entre a origem e o destino.

## 7. Estudos de caso

Foram utilizados os seguintes grafos ponderados:

| Grafo | Quantidade de vértices |
|---|---:|
| W_1 | 10.000 |
| W_2 | 25.000 |
| W_3 | 100.000 |
| W_4 | 1.000.000 |
| W_5 | 10.000.000 |

Os estudos de caso executados utilizaram o Dijkstra com heap para calcular distâncias e caminhos mínimos a partir do vértice de origem 10.

Os destinos avaliados foram 20, 30, 40, 50 e 60.

Os estudos foram executados para W_1, W_2, W_3 e W_4.

O W_5 não foi executado devido à limitação de memória disponível no computador utilizado nos experimentos.

## 8. Rede de colaboração entre pesquisadores

O projeto também contempla uma rede de colaboração entre pesquisadores da área de Computação.

Nessa rede:
- Os vértices representam pesquisadores;
- As arestas representam relações de colaboração;
- Os pesos representam a proximidade entre pesquisadores, conforme os dados fornecidos.

Foi utilizado o algoritmo de Dijkstra para calcular distâncias e caminhos mínimos a partir de Edsger W. Dijkstra.

Entre os pesquisadores avaliados estavam Alan M. Turing, J. B. Kruskal, Jon M. Kleinberg, Éva Tardos e Daniel R. Figueiredo.

Quando não existe conexão entre dois pesquisadores na rede, o resultado indica que não há caminho entre eles.

## 9. Experimentos de desempenho

Foram realizadas medições para comparar o Dijkstra com vetor e com heap.

Os tempos abaixo são resultados efetivamente obtidos durante os testes.

| Grafo | Método | Tempo médio |
|---|---|---:|
| W_1 | Vetor | 0,143998 s |
| W_1 | Heap | 0,005890 s |
| W_2 | Vetor | 1,267311 s |
| W_2 | Heap | 0,022156 s |
| W_3 | Vetor | 21,719771 s |
| W_3 | Heap | 0,170641 s |
| W_4 | Heap | 3,761952 s |

No W_4, não foi realizada a medição com vetor. O W_5 também não participou do benchmark.

A quantidade de execuções variou conforme o tamanho do grafo e os recursos disponíveis.

## 10. Verificação das implementações

Foi realizado um teste comparando as distâncias calculadas pelas duas implementações do Dijkstra no grafo W_1.

O teste utilizou o vértice 10 como origem e comparou as distâncias dos 10.000 vértices.

Resultado obtido:

```text
Testando Dijkstra com vetor e heap...

===== RESULTADO =====
APROVADO: as distancias sao iguais!
```

Nenhuma divergência foi encontrada entre as distâncias calculadas pelas duas implementações.

## 11. Compilação

O projeto utiliza C++17 e pode ser compilado com o compilador g++.

No Windows, utilizando o caminho configurado para o compilador:

```powershell
& "C:\Users\Antonio Sousa\Documents\GitHub\ucrt64\bin\g++.exe" -std=c++17 -O2 -Wall -Wextra -I .\include .\include\src\main.cpp .\include\src\Graph.cpp .\include\src\ResearcherNetwork.cpp -o .\programa.exe
```

## 12. Execução

Após a compilação:

```powershell
.\programa.exe
```

O programa apresenta as opções disponíveis para executar os estudos de caso e processar a rede de colaboração.

## 13. Requisitos

- C++17 ou superior;
- Compilador g++;
- Memória RAM compatível com o tamanho dos grafos processados;
- Sistema operacional Windows ou ambiente compatível com C++.

## 14. Repositório

Código-fonte:

https://github.com/sousacost/Estrutura_de_Dados

## Autor

**Antonio Sousa**

Projeto acadêmico desenvolvido para a disciplina de Estrutura de Dados.