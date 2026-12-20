#pragma once

#include <map>
#include <vector>

#include "core/Constants.hpp"
#include "staff/Foreman.hpp"
#include "staff/Worker.hpp"

struct WorkSchedule {
    Foreman* foreman = nullptr;
    double hours_per_day = constants::kDefaultWorkdayHours;
    std::map<int, std::vector<Worker*>> shifts;

    void add_shift(int day, Worker& worker);
    std::vector<Worker*> workers_on(int day) const;
    double total_hours() const;
};
