#include "station.h"
#include "step.h"

Station::~Station() {
    for (auto & step : steps){
        delete step;
        step = nullptr;
    }
}

Station::Station(std::string n, int i, int j) {
    name = std::move(n);
    x = i;
    y = j;
}

std::string Station::getName() const{
    return name;
}

std::vector<int> Station::getPosition() const {
    return std::vector<int>{x, y};
}

std::vector<Step *> Station::getSteps() const {
    return steps;
}

void Station::addStep(Step *step) {
    steps.push_back(step);
}

std::vector<Station*> generate_stations(){
    std::string names[10] = {"A", "B", "C", "D", "E", "F", "G", "H", "I", "J"};
    std::vector<Station*> stations;

    for(int i = 0; i < (sizeof(names) / sizeof(names[0])); i++){
        auto* j = new Station{names[i], rand()%15, rand()%15};
        stations.push_back(j);
    }
    return stations;
}