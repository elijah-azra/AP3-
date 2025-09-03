#ifndef AP_3_DIJKSTRA_S_ALGORITME_ELIJAH_AZRA_STEP_H
#define AP_3_DIJKSTRA_S_ALGORITME_ELIJAH_AZRA_STEP_H
#include <cmath>
#include <vector>

class Station;

class Step{
public:
    Station* from;
    Station* to;
    int travel_type; // speed coefficient and transport identifier, 1 is car, 2 is train, 3 is plane.
    double weight;
    Step(Station* f, Station* t, int travel_type);
    Station* getFrom() const;
    Station* getTo() const;
    double getWeight() const;
};

std::vector<Station*> generate_steps(std::vector<Station*>& sts);


#endif //AP_3_DIJKSTRA_S_ALGORITME_ELIJAH_AZRA_STEP_H
