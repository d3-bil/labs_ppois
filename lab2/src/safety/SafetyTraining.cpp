#include "safety/SafetyTraining.hpp"

#include <algorithm>

bool SafetyTraining::is_attended(const Worker& worker) const {
    return std::find(participants.begin(), participants.end(), &worker) != participants.end();
}

void SafetyTraining::enroll(Worker& worker) {
    if (!is_attended(worker)) participants.push_back(&worker);
}
