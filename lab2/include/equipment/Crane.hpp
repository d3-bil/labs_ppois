#pragma once

#include "equipment/Equipment.hpp"

struct Crane : Equipment {
    double max_load = 0.0;
    double height_m = 0.0;

    bool can_lift(double weight) const;
    void lift(double weight);
};
