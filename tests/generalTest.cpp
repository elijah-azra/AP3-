#include <cassert>
#include <iostream>
#include "station.h"
#include "step.h"
#include "general.h"
#include "data_structures.h"

void testDijkstraBasic() {
    // Create 4 stations manually
    Station* A = new Station("A", 0, 0);
    Station* B = new Station("B", 0, 1);
    Station* C = new Station("C", 1, 0);
    Station* D = new Station("D", 1, 1);

    std::vector<Station*> stations = {A, B, C, D};

    // Manually add steps (edges)
    // A-B: 1, A-C: 2, B-D: 3, C-D: 1
    Step* AB = new Step(A, B, 1); AB->weight = 1;
    Step* AC = new Step(A, C, 1); AC->weight = 2;
    Step* BD = new Step(B, D, 1); BD->weight = 3;
    Step* CD = new Step(C, D, 1); CD->weight = 1;

    A->addStep(AB); B->addStep(AB); // undirected
    A->addStep(AC); C->addStep(AC);
    B->addStep(BD); D->addStep(BD);
    C->addStep(CD); D->addStep(CD);

    std::cout << "Running Dijkstra test..." << std::endl;

    // Run Dijkstra
    Dijkstra(A, stations);

    // Here we can't access the internal distance map, so the output should print:
    // distance to A: 0
    // distance to B: 1
    // distance to C: 2
    // distance to D: 3  (A->C->D is shorter than A->B->D)
    
    // Clean up
    delete AB; delete AC; delete BD; delete CD;
    delete A; delete B; delete C; delete D;

    std::cout << "Dijkstra basic test finished." << std::endl;
}

int main() {
    testDijkstraBasic();
    return 0;
}