#include "equipment/Excavator.hpp"

#include "core/Constants.hpp"

double Excavator::dig_volume(double hours) const {
    return bucket_volume * constants::kBucketCyclesPerHour * hours;
}

double Excavator::fuel_needed(double hours) const {
    return fuel_per_hour * hours;
}
