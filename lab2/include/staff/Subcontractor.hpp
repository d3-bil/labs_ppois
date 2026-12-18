#pragma once

#include <string>

#include "core/ContactInfo.hpp"

struct Subcontractor {
    std::string name;
    std::string speciality;
    double rate_per_day = 0.0;
    ContactInfo contact;
    int booked_days = 0;

    double cost_for(int days) const;
    void book(int days);
    int free_days() const;
};
