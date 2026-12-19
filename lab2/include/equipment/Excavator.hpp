#pragma once

#include "equipment/Equipment.hpp"

struct Excavator : Equipment {
    double bucket_volume = 0.0;
    double fuel_per_hour = 0.0;

    double dig_volume(double hours) const;
    double fuel_needed(double hours) const;
};
