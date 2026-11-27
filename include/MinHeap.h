
#ifndef MIN_HEAP_H
#define MIN_HEAP_H

#include <vector>
#include <stdexcept>
#include <utility>

// Heap mínimo indexado para o algoritmo de Dijkstra
class MinHeap {
private:
    std::vector<int> heap;
    std::vector<double> distance;
    std::vector<int> position;

    // Troca dois vértices de posição
    void swapNodes(int i, int j) {
        std::swap(heap[i], heap[j]);

        position[heap[i]] = i;
        position[heap[j]] = j;
    }

    // Move um elemento para cima
    void siftUp(int i) {
        while (i > 0) {
            int parent = (i - 1) / 2;

            if (distance[heap[i]] >= distance[heap[parent]]) {
                break;
            }

            swapNodes(i, parent);
            i = parent;
        }
    }

    // Move um elemento para baixo
    void siftDown(int i) {
        int size = static_cast<int>(heap.size());

        while (true) {
            int smallest = i;
            int left = 2 * i + 1;
            int right = 2 * i + 2;

            if (left < size &&
                distance[heap[left]] < distance[heap[smallest]]) {
                smallest = left;
            }

            if (right < size &&
                distance[heap[right]] < distance[heap[smallest]]) {
                smallest = right;
            }

            if (smallest == i) {
                break;
            }

            swapNodes(i, smallest);
            i = smallest;
        }
    }

public:
    // Construtor
    explicit MinHeap(int numVertices)
        : distance(numVertices + 1),
          position(numVertices + 1, -1) {
    }

    // Verifica se está vazio
    bool empty() const {
        return heap.empty();
    }

    // Verifica se o vértice está no heap
    bool contains(int vertex) const {
        return position[vertex] != -1;
    }

    // Insere um vértice
    void insert(int vertex, double newDistance) {
        if (contains(vertex)) {
            update(vertex, newDistance);
            return;
        }

        distance[vertex] = newDistance;
        heap.push_back(vertex);

        position[vertex] = static_cast<int>(heap.size()) - 1;

        siftUp(position[vertex]);
    }

    // Atualiza a distância de um vértice
    void update(int vertex, double newDistance) {
        if (!contains(vertex)) {
            insert(vertex, newDistance);
            return;
        }

        if (newDistance >= distance[vertex]) {
            return;
        }

        distance[vertex] = newDistance;
        siftUp(position[vertex]);
    }

    // Retira o vértice de menor distância
    int extractMin() {
        if (empty()) {
            throw std::runtime_error("Heap vazio.");
        }

        int minimum = heap[0];

        swapNodes(0, static_cast<int>(heap.size()) - 1);

        heap.pop_back();
        position[minimum] = -1;

        if (!heap.empty()) {
            siftDown(0);
        }

        return minimum;
    }

    // Consulta a distância de um vértice
    double getDistance(int vertex) const {
        return distance[vertex];
    }
};

#endif
