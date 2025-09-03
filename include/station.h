#ifndef AP_3_DIJKSTRA_S_ALGORITME_ELIJAH_AZRA_STATION_H
#define AP_3_DIJKSTRA_S_ALGORITME_ELIJAH_AZRA_STATION_H
#include <vector>
#include <string>


class Step;

class Station{
public:
    std::string name;
    std::vector<Step*> steps;
    int x;
    int y;
    ~Station();
    Station(std::string n, int i, int j);
    std::string getName() const;
    std::vector<int> getPosition() const;
    void addStep(Step* step);
    std::vector<Step*> getSteps() const;
};

std::vector<Station*> generate_stations();

#endif //AP_3_DIJKSTRA_S_ALGORITME_ELIJAH_AZRA_STATION_H
