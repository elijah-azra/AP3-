#include <cassert>
#include <iostream>
#include "station.h"
#include "step.h"

// Fake distance + angle if not already in general.h for test purposes
// comment this block if you already have them defined in general.h

int main() {
    // === Test 1: Step constructor and weight ===
    Station* A = new Station("A", 0, 0);
    Station* B = new Station("B", 3, 4); // distance = 5

    Step* car_step = new Step(A, B, 1); // travel_type = 1
    assert(car_step->getFrom() == A);
    assert(car_step->getTo() == B);
    assert(std::abs(car_step->getWeight() - 5.0) < 1e-6); // weight should be 5
    std::cout << "Car step weight correct ✅\n";

    Step* train_step = new Step(A, B, 2);
    assert(std::abs(train_step->getWeight() - 2.5) < 1e-6); // distance / 2
    std::cout << "Train step weight correct ✅\n";

    Step* plane_step = new Step(A, B, 5);
    assert(std::abs(plane_step->getWeight() - 1.0) < 1e-6); // distance / 5
    std::cout << "Plane step weight correct ✅\n";

    // === Test 2: generate_steps ===
    std::vector<Station*> stations = {A, B};
    auto result = generate_steps(stations);

    // Each station should have at least one step
    for (auto s : result) {
        auto steps = s->getSteps();
        assert(!steps.empty());
    }
    std::cout << "generate_steps produced steps ✅\n";

    // Cleanup
    for (auto s : result) delete s;

    std::cout << "All Step tests passed 🎉\n";
    return 0;
}
