#include "equipment/EquipmentRental.hpp"

#include <algorithm>

double EquipmentRental::total_cost() const {
    return equipment->daily_cost * days;
}

bool EquipmentRental::is_overdue(int today) const {
    return today > started_day + days;
}

double EquipmentRental::penalty(int today) const {
    int late_days = std::max(0, today - started_day - days);
    return late_days * equipment->daily_cost * (1 + penalty_rate);
}
