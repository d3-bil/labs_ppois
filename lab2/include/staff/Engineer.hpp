#pragma once

#include <string>

#include "core/Constants.hpp"
#include "projects/Blueprint.hpp"
#include "staff/Employee.hpp"

struct Engineer : Employee {
    std::string specialization;
    std::string license_number;
    int max_floors = constants::kDefaultMaxFloors;

    bool approve_blueprint(Blueprint& blueprint);
    double calc_load(const Blueprint& blueprint) const;
    double estimate_concrete(const Blueprint& blueprint) const;
};
