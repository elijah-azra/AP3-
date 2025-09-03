#include <cassert>
#include <iostream>
#include "station.h"
#include "step.h"

// Stubs if not already in general.h

int main() {
    // === Setup 3 stations on a line ===
    Station* A = new Station("A", 0, 0);
    Station* B = new Station("B", 5, 0);
    Station* C = new Station("C", 10, 0);
    std::vector<Station*> sts = {A, B, C};

    auto result = generate_steps(sts);

    // === Test 1: Car steps must exist between each pair (i->j) ===
    for (auto s : result) {
        bool hasCar = false;
        for (auto step : s->getSteps()) {
            if (step->travel_type == 1) {
                hasCar = true;
                break;
            }
        }
        assert(hasCar);
    }
    std::cout << "Car steps exist ✅\n";

    // === Test 2: Plane step must exist (to farthest station) ===
    bool A_has_plane = false;
    for (auto step : A->getSteps()) {
        if (step->travel_type == 3 && step->getTo()->getName() == "C") {
            A_has_plane = true;
        }
    }
    assert(A_has_plane);
    std::cout << "Plane step A→C exists ✅\n";

    // === Test 3: Train steps should connect intermediates ===
    bool A_has_train_B = false;
    for (auto step : A->getSteps()) {
        if (step->travel_type == 2 && step->getTo()->getName() == "B") {
            A_has_train_B = true;
        }
    }
    assert(A_has_train_B);
    std::cout << "Train step A→B exists ✅\n";

    // === Cleanup ===
    for (auto s : result) delete s;

    std::cout << "All generate_steps tests passed 🎉\n";
    return 0;
}
