#include "equipment/Crane.hpp"

#include "core/Constants.hpp"
#include "core/Exceptions.hpp"

bool Crane::can_lift(double weight) const {
    return weight <= max_load;
}

void Crane::lift(double weight) {
    if (!can_lift(weight)) throw SafetyViolationException("Перегруз крана");
    wear(constants::kCraneLiftWearHours);
}
