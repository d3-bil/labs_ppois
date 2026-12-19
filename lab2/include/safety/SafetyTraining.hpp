#pragma once

#include <string>
#include <vector>

#include "staff/Worker.hpp"

struct SafetyTraining {
    std::string topic;
    int day = 0;
    double duration_hours = 0.0;
    std::vector<Worker*> participants;

    bool is_attended(const Worker& worker) const;
    void enroll(Worker& worker);
};
