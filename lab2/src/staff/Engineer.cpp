#include "staff/Engineer.hpp"

bool Engineer::approve_blueprint(Blueprint& blueprint) {
    if (blueprint.floors > max_floors) return false;
    blueprint.approve();
    return true;
}

double Engineer::calc_load(const Blueprint& blueprint) const {
    return blueprint.volume() * constants::kLoadPerCubicMeter;
}

double Engineer::estimate_concrete(const Blueprint& blueprint) const {
    return blueprint.volume() * constants::kConcretePerCubicMeter;
}
