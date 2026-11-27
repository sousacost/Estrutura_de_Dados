
#include <iostream>
#include <iomanip>
#include <vector>
#include <limits>
#include "Graph.h"

int main() {
    try {
        Graph graph(
          "include/src/data/grafo_W_4 (1).txt44/grafo_W_4.txt",
            Representation::ADJACENCY_LIST
        );

        int origem = 10;

        std::vector<int> destinos = {20, 30, 40, 50, 60};

        std::cout << "Calculando caminhos minimos...\n";

        DijkstraResult resultado = graph.dijkstraHeap(origem);

        std::cout << std::fixed << std::setprecision(6);

      std::cout << "\n===== ESTUDO DE CASO W_4 =====\n";
        std::cout << "Origem: " << origem << "\n";

        for (int destino : destinos) {
            std::cout << "\nDestino: " << destino << "\n";

            if (resultado.distance[destino] ==
                std::numeric_limits<double>::infinity()) {
                std::cout << "Distancia: INFINITA\n";
                std::cout << "Caminho: nao existe\n";
                continue;
            }

            std::cout << "Distancia minima: "
                      << resultado.distance[destino] << "\n";

            std::vector<int> caminho =
                graph.getShortestPath(resultado, destino);

            std::cout << "Caminho minimo: ";

            for (size_t i = 0; i < caminho.size(); i++) {
                std::cout << caminho[i];

                if (i + 1 < caminho.size())
                    std::cout << " -> ";
            }

            std::cout << "\n";
        }

    } catch (const std::exception& e) {
        std::cerr << "Erro: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
