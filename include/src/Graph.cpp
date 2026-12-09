#include <queue>
#include "../Graph.h"
#include "../MinHeap.h"

#include <algorithm>
#include <fstream>
#include <limits>
#include <queue>
#include <stdexcept>
#include <vector>

// =====================================================
// CONSTRUTOR
// =====================================================

Graph::Graph(
    const std::string& filename,
    Representation representation,
    int firstVertex
)
    : numVertices(0),
      numEdges(0),
      firstVertex(firstVertex),
      representation(representation),
      hasNegativeWeight(false) {

    if (firstVertex != 0 && firstVertex != 1) {
        throw std::invalid_argument(
            "A numeracao deve comecar em 0 ou 1."
        );
    }

    loadFromFile(filename);
}
// =====================================================
// LEITURA DO ARQUIVO
// =====================================================

void Graph::loadFromFile(const std::string& filename) {

    std::ifstream file(filename);

    if (!file.is_open()) {
        throw std::runtime_error("Nao foi possivel abrir o arquivo.");
    }

    if (!(file >> numVertices) || numVertices <= 0) {
        throw std::runtime_error("Quantidade de vertices invalida.");
    }

    if (representation == Representation::ADJACENCY_LIST) {
        adjacencyList.resize(numVertices + 1);
    } else {
        adjacencyMatrix.assign(
            numVertices + 1,
            std::vector<double>(numVertices + 1, 0.0)
        );

        adjacencyMatrixExists.assign(
            numVertices + 1,
            std::vector<bool>(numVertices + 1, false)
        );
    }

    int u, v;
    double weight;

    while (file >> u >> v >> weight) {

        if (u < 1 || u > numVertices ||
            v < 1 || v > numVertices) {
            throw std::runtime_error("Vertice invalido no arquivo.");
        }

        if (weight < 0) {
            hasNegativeWeight = true;
        }

        if (representation == Representation::ADJACENCY_LIST) {
            addEdgeToList(u, v, weight);
        } else {
            addEdgeToMatrix(u, v, weight);
        }

        numEdges++;
    }

    if (!file.eof()) {
        throw std::runtime_error("Erro na leitura das arestas.");
    }
}

// =====================================================
// ADICIONAR ARESTAS
// =====================================================

void Graph::addEdgeToList(int u, int v, double weight) {

    // Grafo nao direcionado: adiciona nos dois sentidos
    adjacencyList[u].push_back({v, weight});
    adjacencyList[v].push_back({u, weight});
}

void Graph::addEdgeToMatrix(int u, int v, double weight) {

    // Grafo nao direcionado: matriz simetrica
    adjacencyMatrix[u][v] = weight;
    adjacencyMatrix[v][u] = weight;

    adjacencyMatrixExists[u][v] = true;
    adjacencyMatrixExists[v][u] = true;
}

// =====================================================
// INFORMACOES DO GRAFO
// =====================================================

int Graph::getNumVertices() const {
    return numVertices;
}

long long Graph::getNumEdges() const {
    return numEdges;
}

// =====================================================
// CALCULO DO GRAU
// =====================================================

int Graph::degree(int vertex) const {

    int result = 0;

    if (representation == Representation::ADJACENCY_LIST) {
        result = static_cast<int>(adjacencyList[vertex].size());
    } else {
        for (int i = 1; i <= numVertices; i++) {
            if (adjacencyMatrixExists[vertex][i]) {
                result++;
            }
        }
    }

    return result;
}

int Graph::getMinDegree() const {

    int minimum = degree(1);

    for (int i = 2; i <= numVertices; i++) {
        if (degree(i) < minimum) {
            minimum = degree(i);
        }
    }

    return minimum;
}

int Graph::getMaxDegree() const {

    int maximum = degree(1);

    for (int i = 2; i <= numVertices; i++) {
        if (degree(i) > maximum) {
            maximum = degree(i);
        }
    }

    return maximum;
}

double Graph::getAverageDegree() const {

    return (2.0 * numEdges) / numVertices;
}

// =====================================================
// BUSCA EM LARGURA (BFS)
// =====================================================

BFSResult Graph::bfs(int startVertex) const {

    if (startVertex < 1 || startVertex > numVertices) {
        throw std::invalid_argument("Vertice inicial invalido.");
    }

    BFSResult result;

    result.parent.assign(numVertices + 1, -1);
    result.level.assign(numVertices + 1, -1);

    std::queue<int> fila;

    result.level[startVertex] = 0;
    fila.push(startVertex);

    while (!fila.empty()) {

        int current = fila.front();
        fila.pop();

        if (representation == Representation::ADJACENCY_LIST) {

            for (const Edge& edge : adjacencyList[current]) {

                int neighbor = edge.destination;

                if (result.level[neighbor] == -1) {

                    result.level[neighbor] =
                        result.level[current] + 1;

                    result.parent[neighbor] = current;

                    fila.push(neighbor);
                }
            }

        } else {

            for (int neighbor = 1;
                 neighbor <= numVertices;
                 neighbor++) {

                if (adjacencyMatrixExists[current][neighbor] &&
                    result.level[neighbor] == -1) {

                    result.level[neighbor] =
                        result.level[current] + 1;

                    result.parent[neighbor] = current;

                    fila.push(neighbor);
                }
            }
        }
    }

    return result;
}

// =====================================================
// SALVAR RESULTADO DA BFS
// =====================================================

void Graph::saveBFSResult(
    const BFSResult& result,
    const std::string& filename
) const {

    std::ofstream file(filename);

    if (!file.is_open()) {
        throw std::runtime_error(
            "Nao foi possivel salvar o resultado da BFS."
        );
    }

    file << "Vertice Pai Nivel\n";

    for (int i = 1; i <= numVertices; i++) {

        file << i << " "
             << result.parent[i] << " "
             << result.level[i] << "\n";
    }
}

// =====================================================
// VERIFICAR PESOS NEGATIVOS
// =====================================================

bool Graph::containsNegativeWeight() const {
    return hasNegativeWeight;
}

// =====================================================
// DIJKSTRA - IMPLEMENTACAO COMPARTILHADA
// =====================================================

DijkstraResult Graph::runDijkstra(
    int startVertex,
    bool useHeap
) const {

    if (startVertex < 1 || startVertex > numVertices) {
        throw std::invalid_argument("Vertice inicial invalido.");
    }

    if (hasNegativeWeight) {
        throw std::runtime_error(
            "Dijkstra nao pode ser executado: "
            "o grafo possui pesos negativos."
        );
    }

    DijkstraResult result;

    const double INF = std::numeric_limits<double>::infinity();

    result.distance.assign(numVertices + 1, INF);
    result.parent.assign(numVertices + 1, -1);

    std::vector<bool> visited(numVertices + 1, false);

    result.distance[startVertex] = 0.0;

    MinHeap heap(numVertices);

    if (useHeap) {
        heap.insert(startVertex, 0.0);
    }

    while (true) {

        int current = -1;

        // Selecao do menor usando vetor
        if (!useHeap) {

            double minimum = INF;

            for (int v = 1; v <= numVertices; v++) {

                if (!visited[v] &&
                    result.distance[v] < minimum) {

                    minimum = result.distance[v];
                    current = v;
                }
            }

            if (current == -1) {
                break;
            }

        } else {

            // Selecao do menor usando heap
            if (heap.empty()) {
                break;
            }

            current = heap.extractMin();
        }

        if (visited[current]) {
            continue;
        }

        visited[current] = true;

        // Funcao para atualizar a distancia de um vizinho
        auto relax = [&](int neighbor, double weight) {

            if (!visited[neighbor] &&
                result.distance[current] + weight <
                result.distance[neighbor]) {

                result.distance[neighbor] =
                    result.distance[current] + weight;

                result.parent[neighbor] = current;

                if (useHeap) {
                    heap.update(
                        neighbor,
                        result.distance[neighbor]
                    );
                }
            }
        };

        // Percorre a lista de adjacencia
        if (representation == Representation::ADJACENCY_LIST) {

            for (const Edge& edge : adjacencyList[current]) {
                relax(edge.destination, edge.weight);
            }

        } else {

            // Percorre a matriz de adjacencia
            for (int neighbor = 1;
                 neighbor <= numVertices;
                 neighbor++) {

                if (adjacencyMatrixExists[current][neighbor]) {
                    relax(
                        neighbor,
                        adjacencyMatrix[current][neighbor]
                    );
                }
            }
        }
    }

    return result;
}

// =====================================================
// DIJKSTRA UTILIZANDO VETOR
// =====================================================

DijkstraResult Graph::dijkstraVector(int startVertex) const {
    return runDijkstra(startVertex, false);
}

// =====================================================
// DIJKSTRA UTILIZANDO HEAP
// =====================================================

DijkstraResult Graph::dijkstraHeap(int startVertex) const {
    return runDijkstra(startVertex, true);
}

// =====================================================
// RECONSTRUIR O MENOR CAMINHO
// =====================================================

std::vector<int> Graph::getShortestPath(
    const DijkstraResult& result,
    int destination
) const {

    if (destination < 1 || destination > numVertices) {
        throw std::invalid_argument("Vertice de destino invalido.");
    }

    if (result.distance.size() !=
            static_cast<std::size_t>(numVertices + 1) ||
        result.parent.size() !=
            static_cast<std::size_t>(numVertices + 1)) {

        throw std::invalid_argument("Resultado de Dijkstra invalido.");
    }

    if (result.distance[destination] ==
        std::numeric_limits<double>::infinity()) {

        return {};
    }

    std::vector<int> path;

    int current = destination;

    while (current != -1) {
        path.push_back(current);
        current = result.parent[current];
    }

    std::reverse(path.begin(), path.end());

    return path;
}

// ========================================
// PARTE 3 - QUESTAO 1
// Verifica se o grafo e 2-colorivel
// ========================================

bool Graph::isTwoColorable() const {

    // -1 = sem cor atribuida durante a verificacao
    // 0 e 1 = as duas cores utilizadas
    std::vector<int> color(numVertices + 1, -1);

    std::queue<int> fila;

    // Verifica todos os componentes do grafo
    for (int start = 1; start <= numVertices; start++) {

        if (color[start] != -1) {
            continue;
        }

        color[start] = 0;
        fila.push(start);

        while (!fila.empty()) {

            int current = fila.front();
            fila.pop();

            if (representation == Representation::ADJACENCY_LIST) {

                for (const Edge& edge : adjacencyList[current]) {

                    int neighbor = edge.destination;

                    if (color[neighbor] == -1) {

                        color[neighbor] = 1 - color[current];
                        fila.push(neighbor);

                    } else if (color[neighbor] == color[current]) {

                        return false;
                    }
                }

            } else {

                for (int neighbor = 1;
                     neighbor <= numVertices;
                     neighbor++) {

                    if (!adjacencyMatrixExists[current][neighbor]) {
                        continue;
                    }

                    if (color[neighbor] == -1) {

                        color[neighbor] = 1 - color[current];
                        fila.push(neighbor);

                    } else if (color[neighbor] == color[current]) {

                        return false;
                    }
                }
            }
        }
    }

    return true;
}


// ========================================
// PARTE 3 - QUESTAO 2
// Menor cor disponivel para um vertice
// ========================================

int Graph::menorCorDisponivel(
    int vertex,
    const std::vector<int>& coloracao
) const {

    if (vertex < 1 || vertex > numVertices) {
        throw std::runtime_error("Vertice invalido.");
    }

    if (static_cast<int>(coloracao.size()) <= numVertices) {
        throw std::runtime_error("Vetor de coloracao invalido.");
    }

    // Um vertice com grau D precisa de no maximo D + 1 cores
    int maxColor = degree(vertex) + 1;

    std::vector<bool> coresUsadas(maxColor + 1, false);

    // Verifica as cores dos vizinhos
    if (representation == Representation::ADJACENCY_LIST) {

        for (const Edge& edge : adjacencyList[vertex]) {

            int neighborColor = coloracao[edge.destination];

            if (neighborColor < 0) {
                throw std::runtime_error("Cor invalida.");
            }

            if (neighborColor > 0 && neighborColor <= maxColor) {
                coresUsadas[neighborColor] = true;
            }
        }

    } else {

        for (int neighbor = 1;
             neighbor <= numVertices;
             neighbor++) {

            if (!adjacencyMatrixExists[vertex][neighbor]) {
                continue;
            }

            int neighborColor = coloracao[neighbor];

            if (neighborColor < 0) {
                throw std::runtime_error("Cor invalida.");
            }

            if (neighborColor > 0 && neighborColor <= maxColor) {
                coresUsadas[neighborColor] = true;
            }
        }
    }

    // Retorna a menor cor positiva ainda disponivel
    for (int color = 1; color <= maxColor; color++) {

        if (!coresUsadas[color]) {
            return color;
        }
    }

    return maxColor + 1;
}
