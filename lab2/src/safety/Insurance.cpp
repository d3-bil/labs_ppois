#include "safety/Insurance.hpp"

#include <algorithm>

#include "core/Exceptions.hpp"

bool Insurance::is_active(int day) const {
    return day <= valid_until;
}

double Insurance::claim(double amount, int day) const {
    if (!is_active(day)) throw SafetyViolationException("Страховка не действует");
    return std::min(amount, coverage);
}

void Insurance::renew(int days) {
    valid_until += days;
}
