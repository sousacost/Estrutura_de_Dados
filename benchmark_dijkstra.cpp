
#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <random>
#include <algorithm>
#include <chrono>

#include "Graph.h"

int main() {
    try {
        std::vector<std::string> arquivos = {
            "include/src/data/grafo_W_1 (1).txt/grafo_W_1.txt",
            "include/src/data/grafo_W_2 (1).txt22/grafo_W_2.txt",
            "include/src/data/grafo_W_3 (1).txt33/grafo_W_3.txt",
            "include/src/data/grafo_W_4 (1).txt44/grafo_W_4.txt"
        };

        int opcao, k, metodo;

        std::cout << "===== COMPARACAO DE DIJKSTRA =====\n";
        std::cout << "1 - W_1\n";
        std::cout << "2 - W_2\n";
        std::cout << "3 - W_3\n";
        std::cout << "4 - W_4\n";

        std::cout << "\nEscolha o grafo: ";
        std::cin >> opcao;

        if (opcao < 1 || opcao > 4) {
            std::cout << "Opcao invalida.\n";
            return 1;
        }

        std::cout << "Quantidade de vertices iniciais (k): ";
        std::cin >> k;

        if (k <= 0) {
            std::cout << "Valor de k invalido.\n";
            return 1;
        }

        std::cout << "\nEscolha a implementacao:\n";
        std::cout << "1 - Dijkstra com vetor\n";
        std::cout << "2 - Dijkstra com heap\n";
        std::cout << "3 - Ambas\n";
        std::cout << "Opcao: ";
        std::cin >> metodo;

        if (metodo < 1 || metodo > 3) {
            std::cout << "Opcao invalida.\n";
            return 1;
        }

        std::cout << "\nCarregando grafo...\n";

        Graph graph(
            arquivos[opcao - 1],
            Representation::ADJACENCY_LIST
        );

        int primeiro = 1;
        int ultimo = graph.getNumVertices();

        std::vector<int> vertices;

        for (int v = primeiro; v <= ultimo; v++) {
            vertices.push_back(v);
        }

        if (k > static_cast<int>(vertices.size())) {
            k = static_cast<int>(vertices.size());
        }

        std::mt19937 gerador(42);
        std::shuffle(vertices.begin(), vertices.end(), gerador);
        vertices.resize(k);

        std::cout << "Vertices: " << graph.getNumVertices() << "\n";
        std::cout << "Arestas: " << graph.getNumEdges() << "\n";
        std::cout << "Quantidade de testes: " << k << "\n";

        double tempoVetor = 0.0;
        double tempoHeap = 0.0;

        if (metodo == 1 || metodo == 3) {
            std::cout << "\nExecutando Dijkstra com vetor...\n";

            for (int i = 0; i < k; i++) {
                auto inicio = std::chrono::steady_clock::now();

                DijkstraResult resultado =
                    graph.dijkstraVector(vertices[i]);

                auto fim = std::chrono::steady_clock::now();

                tempoVetor +=
                    std::chrono::duration<double>(fim - inicio).count();

                std::cout << "Vetor: " << i + 1 << "/" << k << "\n";
            }

            std::cout << "Tempo total vetor: "
                      << tempoVetor << " segundos\n";
            std::cout << "Media vetor: "
                      << tempoVetor / k << " segundos\n";
        }

        if (metodo == 2 || metodo == 3) {
            std::cout << "\nExecutando Dijkstra com heap...\n";

            for (int i = 0; i < k; i++) {
                auto inicio = std::chrono::steady_clock::now();

                DijkstraResult resultado =
                    graph.dijkstraHeap(vertices[i]);

                auto fim = std::chrono::steady_clock::now();

                tempoHeap +=
                    std::chrono::duration<double>(fim - inicio).count();

                std::cout << "Heap: " << i + 1 << "/" << k << "\n";
            }

            std::cout << "Tempo total heap: "
                      << tempoHeap << " segundos\n";
            std::cout << "Media heap: "
                      << tempoHeap / k << " segundos\n";
        }

        std::cout << std::fixed << std::setprecision(6);

        std::cout << "\n===== RESULTADOS =====\n";
        std::cout << "Grafo: W_" << opcao << "\n";
        std::cout << "Quantidade de testes: " << k << "\n";

        if (metodo == 1 || metodo == 3) {
            std::cout << "Vetor - Total: " << tempoVetor
                      << " s | Media: " << tempoVetor / k << " s\n";
        }

        if (metodo == 2 || metodo == 3) {
            std::cout << "Heap - Total: " << tempoHeap
                      << " s | Media: " << tempoHeap / k << " s\n";
        }

    } catch (const std::exception& e) {
        std::cerr << "\nErro: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
