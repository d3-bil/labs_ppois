#pragma once

#include <string>
#include <vector>

#include "staff/Worker.hpp"

struct Task {
    std::string name;
    int duration_days = 1;
    std::vector<Worker*> assigned;
    double progress = 0.0;
    bool done = false;

    void assign_worker(Worker& worker);
    void advance(int days);
    void finish();
};
