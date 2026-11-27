
#include "../ResearcherNetwork.h"
#include "../MinHeap.h"

#include <iostream>
#include <fstream>
#include <iomanip>
#include <limits>
#include <algorithm>
#include <stdexcept>
#include <cmath>

// Construtor
ResearcherNetwork::ResearcherNetwork(
    const std::string& graphFile,
    const std::string& namesFile
) {
    loadGraph(graphFile);
    loadNames(namesFile);
}

// Carrega o grafo
void ResearcherNetwork::loadGraph(const std::string& filename) {
    std::ifstream file(filename);

    if (!file.is_open()) {
        throw std::runtime_error(
            "Nao foi possivel abrir o arquivo: " + filename
        );
    }

    file >> numVertices;

    if (!file || numVertices <= 0) {
        throw std::runtime_error("Quantidade de vertices invalida.");
    }

    // IDs começam em 1
    adjacencyList.resize(numVertices + 1);

    int origin;
    int destination;
    double weight;

    while (file >> origin >> destination >> weight) {

        if (origin < 1 || origin > numVertices ||
            destination < 1 || destination > numVertices) {

            throw std::runtime_error("Vertice fora do intervalo.");
        }

        if (!std::isfinite(weight) || weight < 0) {
            throw std::runtime_error("Peso invalido encontrado.");
        }

        // Grafo nao direcionado
        adjacencyList[origin].push_back({destination, weight});
        adjacencyList[destination].push_back({origin, weight});

        numEdges++;
    }

    std::cout << "Grafo carregado com sucesso.\n";
}

// Carrega os nomes
void ResearcherNetwork::loadNames(const std::string& filename) {
    std::ifstream file(filename);

    if (!file.is_open()) {
        throw std::runtime_error(
            "Nao foi possivel abrir o arquivo: " + filename
        );
    }

    // IDs começam em 1
    researcherNames.resize(numVertices + 1);

    std::string line;

    while (std::getline(file, line)) {

        if (line.empty()) {
            continue;
        }

        std::size_t comma = line.find(',');

        if (comma == std::string::npos) {
            continue;
        }

        try {
            int id = std::stoi(line.substr(0, comma));

            if (id >= 1 && id <= numVertices) {

                std::string name = line.substr(comma + 1);

                std::size_t first =
                    name.find_first_not_of(" \t\r");

                std::size_t last =
                    name.find_last_not_of(" \t\r");

                if (first != std::string::npos) {
                    name = name.substr(first, last - first + 1);
                } else {
                    name.clear();
                }

                researcherNames[id] = name;
            }
        }
        catch (const std::exception&) {
            // Ignora linhas invalidas
        }
    }

    std::cout << "Nomes dos pesquisadores carregados.\n";
}

// Dijkstra com MinHeap
ResearcherNetwork::DijkstraResult
ResearcherNetwork::dijkstra(int source) const {

    const double INF =
        std::numeric_limits<double>::infinity();

    if (source < 1 || source > numVertices) {
        throw std::runtime_error("Vertice de origem invalido.");
    }

    DijkstraResult result;

    // Vetores com tamanho N + 1
    result.distance.assign(numVertices + 1, INF);
    result.parent.assign(numVertices + 1, -1);

    std::vector<bool> visited(numVertices + 1, false);

    MinHeap heap(numVertices);

    result.distance[source] = 0.0;
    heap.insert(source, 0.0);

    while (!heap.empty()) {

        int current = heap.extractMin();

        if (visited[current]) {
            continue;
        }

        visited[current] = true;

        for (const Edge& edge : adjacencyList[current]) {

            int neighbor = edge.destination;

            if (visited[neighbor]) {
                continue;
            }

            double newDistance =
                result.distance[current] + edge.weight;

            if (newDistance < result.distance[neighbor]) {

                result.distance[neighbor] = newDistance;
                result.parent[neighbor] = current;

                heap.insert(neighbor, newDistance);
            }
        }
    }

    return result;
}

// Reconstrói o caminho mínimo
std::vector<int> ResearcherNetwork::getPath(
    const DijkstraResult& result,
    int source,
    int destination
) const {

    std::vector<int> path;

    if (destination < 1 || destination > numVertices) {
        return path;
    }

    if (!std::isfinite(result.distance[destination])) {
        return path;
    }

    int current = destination;

    while (current != -1) {

        path.push_back(current);

        if (current == source) {
            break;
        }

        current = result.parent[current];
    }

    if (path.empty() || path.back() != source) {
        return {};
    }

    std::reverse(path.begin(), path.end());

    return path;
}

// Executa a análise
void ResearcherNetwork::run() {

    const int source = 2722;

    const int targets[] = {
        11365,
        471365,
        5709,
        11386,
        343930
    };

    std::cout << "\n========================================\n";
    std::cout << "     REDE DE COLABORACAO CIENTIFICA\n";
    std::cout << "========================================\n";

    std::cout << "Vertices: " << numVertices << '\n';
    std::cout << "Arestas: " << numEdges << '\n';

    if (researcherNames[source].empty()) {
        throw std::runtime_error(
            "Pesquisador de origem nao encontrado."
        );
    }

    std::cout << "\nOrigem: "
              << researcherNames[source] << '\n';

    std::cout << "\nExecutando Dijkstra com MinHeap...\n";

    DijkstraResult result = dijkstra(source);

    std::cout << "Calculo concluido.\n";

    std::cout << std::fixed << std::setprecision(10);

    for (int destination : targets) {

        std::cout << "\n----------------------------------------\n";

        std::cout << "Destino: ";

        if (researcherNames[destination].empty()) {
            std::cout << "Nome nao encontrado\n";
        } else {
            std::cout << researcherNames[destination] << '\n';
        }

        if (!std::isfinite(result.distance[destination])) {

            std::cout << "Distancia: INFINITA\n";
            std::cout << "Nao existe caminho entre os pesquisadores.\n";

            continue;
        }

        std::vector<int> path =
            getPath(result, source, destination);

        std::cout << "Distancia minima: "
                  << result.distance[destination] << '\n';

        std::cout << "Caminho minimo:\n";

        for (std::size_t i = 0; i < path.size(); i++) {

            int id = path[i];

            std::cout << researcherNames[id]
                      << " [" << id << "]";

            if (i + 1 < path.size()) {
                std::cout << " ->\n";
            }
        }

        std::cout << '\n';
    }

    std::cout << "\n========================================\n";
    std::cout << "       ANALISE FINALIZADA\n";
    std::cout << "========================================\n";
}
