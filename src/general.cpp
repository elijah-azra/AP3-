#include <vector>
#include <iostream>
#include <cmath>
#include "general.h"
#include "step.h"
#include "station.h"
#include "data_structures.h"
#include <limits>
#include <vector>
#include <unordered_map>
#include <algorithm>


float distance(const std::vector<int>& i, const std::vector<int>& j){
    float result = 0;
    for(int k = 0; k<i.size(); k++){
        float l = std::abs(i[k] - j[k]);
        result += l*l;
    }
    return std::sqrt(result);
}

std::vector<int> normalize(const std::vector<int>& i, const std::vector<int>& j){
    if(i.size() != j.size()){
        std::cout << "vector dimensions not equal, check if stations are in the same space";
        abort();
    }
    std::vector<int> return_vector;
    for(int k = 0; k<i.size(); k++){
        return_vector.push_back(j[k] - i[k]);
    }
    return return_vector;
}

bool angle(const std::vector<int>& O, const std::vector<int>& i_O, const std::vector<int>& j_O){
    std::vector<int> i = normalize(O, i_O);
    std::vector<int> j = normalize(O, j_O);
    double dot = i[0]*j[0] + i[1]*j[1];
    double mag = sqrt(i[0]*i[0] + i[1]*i[1])* sqrt(j[0]*j[0] + j[1]*j[1]);
    if(acos(dot/mag) < 0.5245988){
        return true;
    }
    else {return false;}
}

std::unordered_map<Station*, std::vector<Step*>> Dijkstra(Station* source, std::vector<Station*>& stations) {
    int n = stations.size();
    float INF = std::numeric_limits<float>::infinity();
    minHeap prio_queue(n * n);
    std::vector<Station*> visited;
    
    Step* empty_step = new Step(source, source, 1);
    source->addStep(empty_step);
    HeapNode* start = new HeapNode(empty_step, {});
    prio_queue.add(start);
    
    std::unordered_map<Station*, std::vector<Step*>> paths;
    std::unordered_map<Station*, float> distance;
    for (auto s:stations){
        distance[s] = INF;
    }
    distance[source] = 0;

    std::cout << "dijkstra starts" << std::endl;
    while (!prio_queue.isEmpty()) {
        HeapNode* current = prio_queue.pop();
        Station* current_station = current->step->getTo();
        
        if (std::find(visited.begin(), visited.end(), current_station) != visited.end()) { 
            continue;
        }

        visited.push_back(current_station);

        paths[current_station] = current->path;

        for (Step* step : current_station->getSteps()) { 
            Station* neighbor = step->getTo(); 
            if (neighbor == current_station) continue;
            float total_distance = distance[current_station] + step->getWeight();

            if(total_distance < distance[neighbor]) {
                distance[neighbor] = total_distance;
                std::vector<Step*> new_path = current->path;
                new_path.push_back(step);
                HeapNode* next = new HeapNode(step, new_path);
                prio_queue.add(next);
            }
        }
        delete current;
    }

    //for (auto [station, dist] : distance){
    //    std::cout << "distance to station " << station->getName() << ": " << dist << std::endl;
    //}
    return paths;
}