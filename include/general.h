#ifndef GENERAL_FUNCTIONS
#define GENERAL_FUNCTIONS
#include <vector>
#include <iostream>
#include <cmath>
#include <unordered_map>

class Station;

class Step;

float distance(const std::vector<int>& i, const std::vector<int>& j);

std::vector<int> normalize(const std::vector<int>& i, const std::vector<int>& j);

bool angle(const std::vector<int>& O, const std::vector<int>& i_O, const std::vector<int>& j_O);

std::unordered_map<Station*, std::vector<Step*>> Dijkstra(Station* source, std::vector<Station*>& stations);


#endif // GENERAL_FUNCTIONS