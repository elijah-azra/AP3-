#include "graph.h"
#include "step.h"
#include "station.h"
#include "general.h"
#include "data_structures.h"
#include <iostream>

Graph::~Graph() {
    for(int i = 0; i < stations.size(); i++){
        delete stations[i];
        stations[i] = nullptr;
    }
}

Graph::Graph(std::vector<Station*> stn, std::vector<std::vector<Step*>> ps) {
    x = 15;
    y = 15;
    stations = std::move(stn);
    paths = std::move(ps);
}

Graph::Graph(std::unordered_map<Station*, std::vector<Step*>> map) {
    x = 15;
    y = 15;
    std::vector<Station*> sts = {};
    std::vector<std::vector<Step*>> stp = {};

    for (auto [station, steps]: map){
        sts.push_back(station);
        stp.push_back(steps);
    }

    stations = std::move(sts);
    paths = std::move(stp);
}

std::vector<std::vector<Step*>> Graph::getPaths() const {return paths;}

std::vector<Station *> Graph::getStations() const {return stations;}

void Graph::outputGraph() {
    std::cout << "station coordinates: " << "\n";
    for(Station* st: stations){
        std::vector<int> posi = st->getPosition();
        std::cout << st->getName() << ": (" << posi[0] << "x, " << posi[1] << "y)" << "\n";
    }
    std::cout << "\n";
    std::cout << "routes: " << "\n";
    for (std::vector<Step*> steps:paths){
        float total_weight = 0;
        std::cout << steps[0]->getFrom()->getName() << " -> ";
        for (Step* s:steps){
            total_weight += s->getWeight();
            std::cout << s->getTo()->getName() << " -> ";
        }
        std::cout << "route length: "<< total_weight << "\n";
    }
}