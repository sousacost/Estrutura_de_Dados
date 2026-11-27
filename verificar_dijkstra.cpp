
#include "Graph.h"

#include <iostream>
#include <cmath>
#include <limits>

int main() {
    try {
        Graph grafo(
            "include/src/data/grafo_W_1 (1).txt/grafo_W_1.txt",
            Representation::ADJACENCY_LIST
        );

        std::cout << "Testando Dijkstra com vetor e heap...\n";

        int origem = 10;

        DijkstraResult resultadoVetor = grafo.dijkstraVector(origem);
        DijkstraResult resultadoHeap = grafo.dijkstraHeap(origem);

        int divergencias = 0;

        for (int v = 1; v <= grafo.getNumVertices(); v++) {
            double d1 = resultadoVetor.distance[v];
            double d2 = resultadoHeap.distance[v];

            bool iguais;

            if (std::isinf(d1) && std::isinf(d2)) {
                iguais = true;
            } else {
                iguais = std::abs(d1 - d2) <= 1e-9;
            }

            if (!iguais) {
                divergencias++;

                if (divergencias <= 10) {
                    std::cout << "Diferenca no vertice " << v
                              << ": vetor = " << d1
                              << ", heap = " << d2 << "\n";
                }
            }
        }

        std::cout << "\n===== RESULTADO =====\n";

        if (divergencias == 0) {
            std::cout << "APROVADO: as distancias sao iguais!\n";
        } else {
            std::cout << "REPROVADO: foram encontradas "
                      << divergencias << " divergencias.\n";
        }

    } catch (const std::exception& e) {
        std::cerr << "Erro: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
