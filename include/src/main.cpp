
#include <iostream>
#include <exception>
#include <chrono>
#include <cmath>
#include <vector>
#include <string>
#include <limits>
#include <iomanip>
#include "../Graph.h"
#include "../ResearcherNetwork.h"

int main() {
    try {
        int opcao;

        std::cout << "====================================\n";
        std::cout << "       TESTE DE GRAFOS PONDERADOS\n";
        std::cout << "====================================\n";

        std::cout << "1 - W_1 (10.000 vertices)\n";
        std::cout << "2 - W_2 (25.000 vertices)\n";
        std::cout << "3 - W_3 (100.000 vertices)\n";
        std::cout << "4 - W_4 (1.000.000 vertices)\n";
        std::cout << "5 - W_5 (10.000.000 vertices)\n";
        std::cout << "6 - Rede de colaboracao entre pesquisadores\n";
        std::cout << "7 - Parte 3 - Coloracao de grafos\n";

        std::cout << "\nEscolha o grafo: ";

        if (!(std::cin >> opcao)) {
            std::cout << "Opcao invalida.\n";
            return 1;
        }

        // Opcao 6: Rede de pesquisadores
        if (opcao == 6) {
            std::cout << "\nCarregando a rede de pesquisadores...\n";

            ResearcherNetwork rede(
                "include/src/data/rede_colaboracao.txt",
                "include/src/data/rede_colaboracao_vertices (1).txt"
            );

            rede.run();

            return 0;
        }

        std::string arquivo;
        int destino;

        switch (opcao) {
            case 1:
                arquivo = "include/src/data/grafo_W_1 (1).txt/grafo_W_1.txt";
                destino = 10000;
                break;

            case 2:
                arquivo = "include/src/data/grafo_W_2 (1).txt22/grafo_W_2.txt";
                destino = 25000;
                break;

            case 3:
                arquivo = "include/src/data/grafo_W_3 (1).txt33/grafo_W_3.txt";
                destino = 100000;
                break;

            case 4: {
                arquivo = "include/src/data/grafo_W_4 (1).txt44/grafo_W_4.txt";
                destino = 1000000;

                std::cout << "\nATENCAO: o W_4 pode consumir muita memoria.\n";
                std::cout << "Confirme que voce fechou os programas desnecessarios.\n";
                std::cout << "Deseja continuar? (S/N): ";

                char confirmacao;
                std::cin >> confirmacao;

                if (confirmacao != 'S' && confirmacao != 's') {
                    std::cout << "Teste cancelado.\n";
                    return 0;
                }
                break;
            }

            case 5:
                std::cout << "\nO W_5 possui 10 milhoes de vertices.\n";
                std::cout << "Com a memoria atualmente disponivel, o teste\n";
                std::cout << "nao sera iniciado para evitar falta de memoria.\n";
                return 0;

            case 7: {
                int escolhaColoracao;

                std::cout << "\n===== PARTE 3 - COLORACAO =====\n";
                std::cout << "Escolha o grafo:\n";
                std::cout << "1 - W_1 (10.000 vertices)\n";
                std::cout << "2 - W_2 (25.000 vertices)\n";
                std::cout << "3 - W_3 (100.000 vertices)\n";
                std::cout << "Opcao: ";

                if (!(std::cin >> escolhaColoracao)) {
                    std::cout << "Opcao invalida.\n";
                    return 1;
                }

                switch (escolhaColoracao) {
                    case 1:
                        arquivo = "include/src/data/grafo_W_1 (1).txt/grafo_W_1.txt";
                        break;

                    case 2:
                        arquivo = "include/src/data/grafo_W_2 (1).txt22/grafo_W_2.txt";
                        break;

                    case 3:
                        arquivo = "include/src/data/grafo_W_3 (1).txt33/grafo_W_3.txt";
                        break;

                    default:
                        std::cout << "Grafo invalido.\n";
                        return 1;
                }

                destino = 0;
                break;
            }

            default:
                std::cout << "Opcao invalida. Escolha de 1 a 7.\n";
                return 1;
        }

        std::cout << "\nCarregando o grafo...\n";

        Graph grafo(arquivo, Representation::ADJACENCY_LIST);

        std::cout << "\n===== INFORMACOES DO GRAFO =====\n";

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
            return 1;
        }

        std::cout << "O grafo nao possui pesos negativos.\n";

        // PARTE 3: COLORACAO DE GRAFOS
        if (opcao == 7) {

            // QUESTAO 1
            std::cout << "\n===== QUESTAO 1 =====\n";

            if (grafo.isTwoColorable()) {
                std::cout << "O grafo e 2-colorivel.\n";
            } else {
                std::cout << "O grafo nao e 2-colorivel.\n";
            }

            // QUESTAO 2
            std::cout << "\n===== QUESTAO 2 =====\n";

            std::vector<int> coloracao(
                grafo.getNumVertices() + 1, 0
            );

            int quantidadeColoridos;

            std::cout << "Quantos vertices ja possuem cor? ";

            if (!(std::cin >> quantidadeColoridos) ||
                quantidadeColoridos < 0 ||
                quantidadeColoridos > grafo.getNumVertices()) {

                std::cout << "Quantidade invalida.\n";
                return 1;
            }

            for (int i = 0; i < quantidadeColoridos; i++) {

                int vertice;
                int cor;

                std::cout << "Informe o vertice e sua cor: ";

                if (!(std::cin >> vertice >> cor)) {
                    std::cout << "Entrada invalida.\n";
                    return 1;
                }

                if (vertice < 1 ||
                    vertice > grafo.getNumVertices() ||
                    cor <= 0 ||
                    coloracao[vertice] != 0) {

                    std::cout << "Vertice ou cor invalida.\n";
                    return 1;
                }

                coloracao[vertice] = cor;
            }

            int verticeAlvo;

            std::cout << "Vertice que deseja colorir: ";

            if (!(std::cin >> verticeAlvo) ||
                verticeAlvo < 1 ||
                verticeAlvo > grafo.getNumVertices()) {

                std::cout << "Vertice invalido.\n";
                return 1;
            }

            if (coloracao[verticeAlvo] != 0) {
                std::cout << "Esse vertice ja possui uma cor.\n";
                return 1;
            }

            int menorCor = grafo.menorCorDisponivel(
                verticeAlvo,
                coloracao
            );

            std::cout << "Menor cor disponivel: "
                      << menorCor << '\n';

            return 0;
        }

        // EXECUCAO DO DIJKSTRA
        int origem = 1;

        std::cout << "\n===== DIJKSTRA COM HEAP =====\n";

        auto inicio = std::chrono::steady_clock::now();

        DijkstraResult resultado = grafo.dijkstraHeap(origem);

        auto fim = std::chrono::steady_clock::now();

        double tempo =
            std::chrono::duration<double>(fim - inicio).count();

        std::cout << std::fixed << std::setprecision(6);

        std::cout << "Tempo de execucao: "
                  << tempo << " segundos\n";

        int alcancados = 0;

        for (int i = 1; i <= grafo.getNumVertices(); i++) {
            if (std::isfinite(resultado.distance[i])) {
                alcancados++;
            }
        }

        std::cout << "Vertices alcancaveis: "
                  << alcancados << '\n';

        std::cout << "\n===== CAMINHO MINIMO =====\n";

        std::vector<int> caminho =
            grafo.getShortestPath(resultado, destino);

        if (caminho.empty()) {
            std::cout << "Nao existe caminho entre "
                      << origem << " e " << destino << ".\n";
        } else {
            std::cout << "Origem: " << origem << '\n';
            std::cout << "Destino: " << destino << '\n';

            std::cout << "Distancia minima: "
                      << resultado.distance[destino] << '\n';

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
        std::cerr << "\nErro: " << erro.what() << '\n';
        return 1;
    }

    return 0;
}
