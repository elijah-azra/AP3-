#include <cassert>
#include <iostream>
#include "Station.h"  // adjust include if needed

// Dummy Step class for testing, since Station depends on it
class Step {
public:
    Station* from;
    Station* to;
    int weight;
    Step(Station* f, Station* t, int w) : from(f), to(t), weight(w) {}
};

int main() {
    // Seed randomness for reproducibility
    srand(42);

    // === Test 1: generate stations ===
    auto stations = generate_stations();
    assert(stations.size() == 10);
    std::cout << "Generated " << stations.size() << " stations ✅\n";

    // Check names are assigned correctly
    std::vector<std::string> expected_names = {"A","B","C","D","E","F","G","H","I","J"};
    for (int i = 0; i < 10; i++) {
        assert(stations[i]->getName() == expected_names[i]);
    }
    std::cout << "Station names match expected ✅\n";

    // Check positions are within [0, 14]
    for (auto s : stations) {
        auto pos = s->getPosition();
        assert(pos.size() == 2);
        assert(pos[0] >= 0 && pos[0] < 15);
        assert(pos[1] >= 0 && pos[1] < 15);
    }
    std::cout << "Station positions valid ✅\n";

    // === Test 2: adding steps ===
    Step* step = new Step(stations[0], stations[1], 5);
    stations[0]->addStep(step);
    auto steps = stations[0]->getSteps();
    assert(steps.size() == 1);
    assert(steps[0]->to == stations[1]);
    std::cout << "Step adding works ✅\n";

    // === Test 3: destructor cleanup ===
    for (auto s : stations) {
        delete s; // should clean up steps without double-delete
    }
    stations.clear();
    std::cout << "Destructor cleanup successful ✅\n";

    std::cout << "All Station tests passed 🎉\n";
    return 0;
}
