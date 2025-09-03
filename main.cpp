#include "graph.h"
#include "station.h"
#include "step.h"
#include "general.h"
#include <iostream>
#include <unordered_map>


int main(){
    std::cout << "START MAIN" << std::endl;
    std::vector<Station*> sts = generate_stations();
    std::cout << "STATIONS GENERATED" << std::endl;
    sts = generate_steps(sts);
    std::cout << "STEP GENERATED" << std::endl;
    Station* source = sts[0];
    std::unordered_map<Station*, std::vector<Step*>> result = Dijkstra(source, sts);
    std::cout << "DIJKSTRA WORKS" << std::endl;
    Graph display = Graph(result);
    display.outputGraph();
    
    for(Station* s:sts){
        delete s;
        s = nullptr;
    }

    return 0;
}
