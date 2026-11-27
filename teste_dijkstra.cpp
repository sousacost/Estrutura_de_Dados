
#include <iostream>
#include <iomanip>
#include <chrono>
#include <cmath>
#include "Graph.h"

int main() {
    try {
        Graph graph(
            "include/src/data/grafo_W_1 (1).txt/grafo_W_1.txt",
            Representation::ADJACENCY_LIST
        );

        std::cout << "Executando Dijkstra com vetor...\n";

        auto inicioVetor = std::chrono::high_resolution_clock::now();
        DijkstraResult vetor = graph.dijkstraVector(1);
        auto fimVetor = std::chrono::high_resolution_clock::now();

        std::cout << "Executando Dijkstra com Heap...\n";

        auto inicioHeap = std::chrono::high_resolution_clock::now();
        DijkstraResult heap = graph.dijkstraHeap(1);
        auto fimHeap = std::chrono::high_resolution_clock::now();

        int diferentes = 0;

        for (int v = 1; v <= graph.getNumVertices(); v++) {
            double a = vetor.distance[v];
            double b = heap.distance[v];

            if (std::isinf(a) && std::isinf(b))
                continue;

            if (std::isinf(a) != std::isinf(b) ||
                std::abs(a - b) > 1e-9) {
                diferentes++;
            }
        }

        double tempoVetor =
            std::chrono::duration<double>(
                fimVetor - inicioVetor
            ).count();

        double tempoHeap =
            std::chrono::duration<double>(
                fimHeap - inicioHeap
            ).count();

        std::cout << std::fixed << std::setprecision(6);

        std::cout << "\n===== COMPARACAO =====\n";
        std::cout << "Vertices: " << graph.getNumVertices() << "\n";
        std::cout << "Tempo com vetor: " << tempoVetor << " segundos\n";
        std::cout << "Tempo com Heap: " << tempoHeap << " segundos\n";
        std::cout << "Distancias diferentes: " << diferentes << "\n";

       int destino = graph.getNumVertices();

        std::cout << "\nDistancia com vetor: "
                  << vetor.distance[destino] << "\n";

        std::cout << "Distancia com Heap: "
                  << heap.distance[destino] << "\n";

        if (diferentes == 0) {
            std::cout << "\nRESULTADO: AS DUAS VERSOES "
                      << "PRODUZIRAM AS MESMAS DISTANCIAS.\n";
        } else {
            std::cout << "\nRESULTADO: EXISTEM DIFERENCAS "
                      << "ENTRE AS VERSOES.\n";
        }

    } catch (const std::exception& e) {
        std::cerr << "Erro: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
