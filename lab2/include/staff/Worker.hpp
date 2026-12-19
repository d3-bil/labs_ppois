#pragma once

#include <string>
#include <vector>

#include "staff/Employee.hpp"
#include "staff/Qualification.hpp"

struct Worker : Employee {
    std::string trade;
    double hourly_rate = 0.0;
    bool busy = false;
    std::vector<Qualification> qualifications;

    void check_rate() const;
    void assign();
    void release();
    double calc_pay(double hours) const;
    bool has_qualification(const std::string& qualification_name, int year) const;
};
