#pragma once
/// Техника и её обслуживание.
#include <algorithm>
#include <cmath>
#include <string>
#include "constants.hpp"
#include "exceptions.hpp"

namespace construction {

struct Equipment {
    std::string name;
    std::string serial;
    double daily_cost = 0.0;
    bool available = true;
    double hours_used = 0.0;

    void reserve() {
        if (!available) throw EquipmentNotAvailableException(name + " занят");
        available = false;
    }
    void return_back() { available = true; }
    void wear(double hours) {
        hours_used += hours;
        if (hours_used > constants::kMaxEquipmentHours) available = false;
    }
};

struct Crane : Equipment {
    double max_load = 0.0;
    double height_m = 0.0;

    bool can_lift(double weight) const { return weight <= max_load; }
    void lift(double weight) {
        if (!can_lift(weight)) throw SafetyViolationException("Перегруз крана");
        wear(constants::kCraneLiftWearHours);
    }
};

struct Excavator : Equipment {
    double bucket_volume = 0.0;
    double fuel_per_hour = 0.0;

    double dig_volume(double hours) const { return bucket_volume * constants::kBucketCyclesPerHour * hours; }
    double fuel_needed(double hours) const { return fuel_per_hour * hours; }
};

struct ConcreteMixer : Equipment {
    double capacity = 1.0;
    int batches_done = 0;

    int batches_needed(double volume) const { return static_cast<int>(std::ceil(volume / capacity)); }
    double mix() {
        ++batches_done;
        return capacity;
    }
};

struct EquipmentRental {
    Equipment* equipment = nullptr;
    int days = 0;
    int started_day = 0;
    double penalty_rate = constants::kDefaultRentalPenaltyRate;

    double total_cost() const { return equipment->daily_cost * days; }
    bool is_overdue(int today) const { return today > started_day + days; }
    double penalty(int today) const {
        int late_days = std::max(0, today - started_day - days);
        return late_days * equipment->daily_cost * (1 + penalty_rate);
    }
};

struct MaintenanceRecord {
    Equipment* equipment = nullptr;
    std::string mechanic_name;
    int day = 0;
    double cost = 0.0;

    void perform() {
        equipment->hours_used = 0.0;
        equipment->available = true;
    }
    bool is_expensive(double limit) const { return cost > limit; }
};

}  // namespace construction
