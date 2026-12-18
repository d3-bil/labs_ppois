#pragma once

#include "core/Constants.hpp"
#include "equipment/Equipment.hpp"

struct EquipmentRental {
    Equipment* equipment = nullptr;
    int days = 0;
    int started_day = 0;
    double penalty_rate = constants::kDefaultRentalPenaltyRate;

    double total_cost() const;
    bool is_overdue(int today) const;
    double penalty(int today) const;
};
