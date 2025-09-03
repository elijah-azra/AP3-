#include "step.h"
#include "station.h"
#include "general.h"

Step::Step(Station *f, Station *t, int tr) {
    from = f;
    to = t;
    travel_type = tr;
    int dx = std::abs(from->getPosition()[0]) - std::abs(to->getPosition()[0]);
    int dy = std::abs(from->getPosition()[1]) - std::abs(to->getPosition()[1]);
    weight = std::sqrt(dx*dx + dy*dy) / travel_type;
}

double Step::getWeight() const {return weight;}

Station *Step::getFrom() const {return from;}

Station *Step::getTo() const {return to;}

std::vector<Station*> generate_steps(std::vector<Station*>& sts){
    int k = sts.size();
    int i = 0;
    while(i<k){
        std::vector<Step*>steps{};
        std::vector<Station*>train_stations{};
        int j = 0;
        Station* max = nullptr;
        float max_distance = 0;
        while (j<k){
            if (i == j) {
                j++;
                continue;
            }
            float plane_distance = distance(sts[i]->getPosition(), sts[j]->getPosition());
            if(plane_distance > max_distance){
                max_distance = plane_distance;
                max = sts[j];
            }

            bool step_added = false;
            for(int h = 0; h < train_stations.size(); h++){
                if(angle(sts[i]->getPosition(), train_stations[h]->getPosition(), sts[j]->getPosition())){
                    if(distance(sts[i]->getPosition(), sts[j]->getPosition()) < distance(sts[i]->getPosition(), train_stations[h]->getPosition())){
                        train_stations[h] = sts[j];
                        step_added = true;
                        break;
                    }
                }
            }
            if (!step_added){
                train_stations.push_back(sts[j]);
            }
            steps.push_back(new Step{sts[i], sts[j], 1});
            j++;

        }
        for(int l = 0; l<train_stations.size(); l++){
            steps.push_back(new Step{sts[i], train_stations[l], 2});
        }
        if(max != nullptr){
            steps.push_back(new Step{sts[i], max, 3});
        }
        for(Step* step : steps){
            sts[i]->addStep(step);
        }

        i++;
    }

    return sts;
}