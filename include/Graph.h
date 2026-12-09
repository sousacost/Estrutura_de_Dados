
#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include <vector>

// Representação do grafo
enum class Representation {
    ADJACENCY_LIST,
    ADJACENCY_MATRIX
};

// Guarda o vizinho e o peso da aresta
struct Edge {
    int destination;
    double weight;
};

// Resultado da busca em largura
struct BFSResult {
    std::vector<int> parent;
    std::vector<int> level;
};

// Resultado do algoritmo de Dijkstra
struct DijkstraResult {
    std::vector<double> distance;
    std::vector<int> parent;
};

class Graph {
private:
    int numVertices;
    long long numEdges;
    int firstVertex;
    Representation representation;

    // Lista de adjacência com pesos
    std::vector<std::vector<Edge>> adjacencyList;

    // Matriz que armazena os pesos
    std::vector<std::vector<double>> adjacencyMatrix;

    // Indica se existe uma aresta entre dois vértices
    std::vector<std::vector<bool>> adjacencyMatrixExists;

    // Informa se o grafo possui algum peso negativo
    bool hasNegativeWeight;

public:
    // Construtor
    // firstVertex = 1 para os grafos W
    // firstVertex = 0 para a rede de pesquisadores
    Graph(
        const std::string& filename,
        Representation representation,
        int firstVertex = 1
    );

    // Informações básicas
    int getNumVertices() const;
    long long getNumEdges() const;
    int getFirstVertex() const;
    int getLastVertex() const;

    int getMinDegree() const;
    int getMaxDegree() const;
    double getAverageDegree() const;

    // BFS
    BFSResult bfs(int startVertex) const;

    // Salva o resultado da BFS em arquivo
    void saveBFSResult(
        const BFSResult& result,
        const std::string& filename
    ) const;

    // Verifica se o grafo possui pesos negativos
    bool containsNegativeWeight() const;

    // Dijkstra utilizando vetor
    DijkstraResult dijkstraVector(int startVertex) const;

    // Dijkstra utilizando heap
    DijkstraResult dijkstraHeap(int startVertex) const;

    // Reconstrói o menor caminho
    std::vector<int> getShortestPath(
        const DijkstraResult& result,
        int destination
    ) const;

        // Parte 3 - Questao 1
    // Verifica se o grafo e 2-colorivel
    bool isTwoColorable() const;

    // Parte 3 - Questao 2
    // Retorna a menor cor disponivel para um vertice
    int menorCorDisponivel(
        int vertex,
        const std::vector<int>& coloracao
    ) const;

private:
    // Leitura do arquivo
    void loadFromFile(const std::string& filename);

    // Operações específicas de cada representação
    void addEdgeToList(int u, int v, double weight);
    void addEdgeToMatrix(int u, int v, double weight);

    int degree(int vertex) const;

    // Implementação compartilhada do algoritmo de Dijkstra
    DijkstraResult runDijkstra(
        int startVertex,
        bool useHeap
    ) const;
};

#endif
