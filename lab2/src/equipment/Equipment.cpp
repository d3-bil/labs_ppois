#include "equipment/Equipment.hpp"

#include "core/Constants.hpp"
#include "core/Exceptions.hpp"

void Equipment::reserve() {
    if (!available) throw EquipmentNotAvailableException(name + " занят");
    available = false;
}

void Equipment::return_back() {
    available = true;
}

void Equipment::wear(double hours) {
    hours_used += hours;
    if (hours_used > constants::kMaxEquipmentHours) available = false;
}
