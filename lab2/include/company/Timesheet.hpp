#pragma once

#include <map>

#include "core/Constants.hpp"
#include "staff/Worker.hpp"

struct Timesheet {
    Worker* worker = nullptr;
    double norm_hours = constants::kDefaultWorkdayHours;
    std::map<int, double> hours;

    void log(int day, double worked_hours);
    double total_hours() const;
    double overtime() const;
};
