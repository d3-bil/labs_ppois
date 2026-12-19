#pragma once

#include <string>

#include "core/Constants.hpp"

struct Blueprint {
    std::string title;
    double area = 0.0;
    int floors = 1;
    int version = 1;
    bool approved = false;

    void approve();
    void revise();
    double volume(double floor_height = constants::kDefaultFloorHeightMeters) const;
};
