#include "safety/Warranty.hpp"

#include <algorithm>

#include "core/Constants.hpp"

bool Warranty::is_valid(int day) const {
    return day <= start_day + years * constants::kDaysPerYear;
}

void Warranty::extend(int extra_years) {
    years += extra_years;
}

bool Warranty::covers(const std::string& item) const {
    return std::find(covered_items.begin(), covered_items.end(), item) != covered_items.end();
}
