#pragma once

#include <string>
#include <vector>

#include "core/Constants.hpp"
#include "staff/Employee.hpp"
#include "staff/Worker.hpp"

struct Foreman : Employee {
    std::vector<Worker*> team;
    double bonus_rate = constants::kDefaultBonusRate;
    std::string site_name;

    void add_worker(Worker& worker);
    void remove_worker(Worker& worker);
    double team_payroll(double hours) const;
};
