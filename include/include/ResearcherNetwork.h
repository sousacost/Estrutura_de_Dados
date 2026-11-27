#ifndef RESEARCHER_NETWORK_H
#define RESEARCHER_NETWORK_H

#include <string>
#include <vector>

class ResearcherNetwork {
private:
    struct Edge {
        int destination;
        double weight;
    };

    struct DijkstraResult {
        std::vector<double> distance;
        std::vector<int> parent;
    };

    std::vector<std::vector<Edge>> adjacencyList;
    std::vector<std::string> researcherNames;

    int numVertices = 0;
    int numEdges = 0;

    void loadGraph(const std::string& filename);
    void loadNames(const std::string& filename);

    DijkstraResult dijkstra(int source) const;

    std::vector<int> getPath(
        const DijkstraResult& result,
        int source,
        int destination
    ) const;

public:
    ResearcherNetwork(
        const std::string& graphFile,
        const std::string& namesFile
    );

    void run();
};

#endif