
#include <iostream>
#include <exception>
#include <chrono>
#include <cmath>
#include <iomanip>
#include <limits>
#include <vector>

#include "../Graph.h"

int main() {
    try {
        // Arquivo ponderado de teste
      Graph grafo(
    "include/src/data/grafo_W_3 (1).txt33/grafo_W_3.txt",
        Representation::ADJACENCY_LIST
);
        std::cout << "===== INFORMACOES DO GRAFO =====\n";

        std::cout << "Vertices: "
                  << grafo.getNumVertices() << '\n';

        std::cout << "Arestas: "
                  << grafo.getNumEdges() << '\n';

        std::cout << "Grau minimo: "
                  << grafo.getMinDegree() << '\n';

        std::cout << "Grau maximo: "
                  << grafo.getMaxDegree() << '\n';

        std::cout << "Grau medio: "
                  << grafo.getAverageDegree() << '\n';

        if (grafo.containsNegativeWeight()) {
            std::cout << "O grafo possui pesos negativos.\n";
        } else {
            std::cout << "O grafo nao possui pesos negativos.\n";
        }

        // Executa BFS
        BFSResult resultadoBFS = grafo.bfs(1);

        grafo.saveBFSResult(
            resultadoBFS,
            "resultado_bfs.txt"
        );

        std::cout << "\nResultado da BFS salvo.\n";

        // Vertice inicial do Dijkstra
        int origem = 1;

        // Vertice de destino para demonstrar o caminho
        int destino = 100000;

        // =========================================
        // DIJKSTRA COM VETOR
        // =========================================

        std::cout << "\n===== DIJKSTRA COM VETOR =====\n";

        auto inicioVetor = std::chrono::steady_clock::now();

        DijkstraResult resultadoVetor =
            grafo.dijkstraVector(origem);

        auto fimVetor = std::chrono::steady_clock::now();

        double tempoVetor =
            std::chrono::duration<double>(
                fimVetor - inicioVetor
            ).count();

        std::cout << "Tempo: "
                  << tempoVetor << " segundos\n";

        // =========================================
        // DIJKSTRA COM HEAP
        // =========================================

        std::cout << "\n===== DIJKSTRA COM HEAP =====\n";

        auto inicioHeap = std::chrono::steady_clock::now();

        DijkstraResult resultadoHeap =
            grafo.dijkstraHeap(origem);

        auto fimHeap = std::chrono::steady_clock::now();

        double tempoHeap =
            std::chrono::duration<double>(
                fimHeap - inicioHeap
            ).count();

        std::cout << "Tempo: "
                  << tempoHeap << " segundos\n";

        // =========================================
        // COMPARACAO DOS RESULTADOS
        // =========================================

        std::cout << "\n===== COMPARACAO =====\n";

        int divergencias = 0;
        int alcançados = 0;

        for (int i = 1; i <= grafo.getNumVertices(); i++) {

            double distanciaVetor =
                resultadoVetor.distance[i];

            double distanciaHeap =
                resultadoHeap.distance[i];

            if (std::isfinite(distanciaVetor)) {
                alcançados++;
            }

            if (std::isfinite(distanciaVetor) !=
                std::isfinite(distanciaHeap)) {

                divergencias++;
            }
            else if (std::isfinite(distanciaVetor) &&
                     std::abs(distanciaVetor - distanciaHeap) > 1e-9) {

                divergencias++;
            }
        }

        std::cout << "Vertices alcancaveis: "
                  << alcançados << '\n';

        if (divergencias == 0) {
            std::cout << "Os dois algoritmos encontraram "
                         "as mesmas distancias.\n";
        } else {
            std::cout << "Foram encontradas "
                      << divergencias
                      << " divergencias.\n";
        }

        // =========================================
        // CAMINHO MINIMO
        // =========================================

        std::cout << "\n===== CAMINHO MINIMO =====\n";

        std::vector<int> caminho =
            grafo.getShortestPath(
                resultadoHeap,
                destino
            );

        if (caminho.empty()) {

            std::cout << "Nao existe caminho entre "
                      << origem << " e " << destino << ".\n";

        } else {

            std::cout << "Origem: " << origem << '\n';
            std::cout << "Destino: " << destino << '\n';

            std::cout << "Distancia minima: "
                      << resultadoHeap.distance[destino]
                      << '\n';

            std::cout << "Caminho: ";

            for (std::size_t i = 0; i < caminho.size(); i++) {

                std::cout << caminho[i];

                if (i + 1 < caminho.size()) {
                    std::cout << " -> ";
                }
            }

            std::cout << '\n';
        }
    }
    catch (const std::exception& erro) {

        std::cerr << "Erro: "
                  << erro.what() << '\n';

        return 1;
    }

    return 0;
}
