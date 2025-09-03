#ifndef AP_3_DIJKSTRA_S_ALGORITME_ELIJAH_AZRA_GRAPH_H
#define AP_3_DIJKSTRA_S_ALGORITME_ELIJAH_AZRA_GRAPH_H
#include <vector>
#include <unordered_map>


class Step;
class Station;

class Graph {
public:
    int x;
    int y; // dimensions
    std::vector<Station*> stations;
    std::vector<std::vector<Step*>> paths;
    ~Graph();
    Graph(std::vector<Station*> stn, std::vector<std::vector<Step*>> ps);
    Graph(std::unordered_map<Station*, std::vector<Step*>> map);
    std::vector<Station*> getStations() const;
    std::vector<std::vector<Step*>> getPaths() const;
    void outputGraph();
};

#endif //AP_3_DIJKSTRA_S_ALGORITME_ELIJAH_AZRA_GRAPH_H
