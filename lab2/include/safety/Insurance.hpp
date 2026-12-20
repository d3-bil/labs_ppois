#pragma once

#include <string>

#include "projects/Project.hpp"

struct Insurance {
    std::string policy_number;
    double coverage = 0.0;
    double premium = 0.0;
    int valid_until = 0;
    Project* project = nullptr;

    bool is_active(int day) const;
    double claim(double amount, int day) const;
    void renew(int days);
};
