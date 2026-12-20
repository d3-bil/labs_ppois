#include "finance/Contract.hpp"

#include <algorithm>

#include "core/Constants.hpp"
#include "core/Exceptions.hpp"

void Contract::sign(int day) {
    if (amount <= 0) throw InvalidProjectDataException("Сумма договора должна быть > 0");
    signed_day = day;
}

bool Contract::is_signed() const {
    return signed_day.has_value();
}

double Contract::penalty(int days_late) const {
    return amount * constants::kDailyPenaltyRate * std::max(0, days_late);
}
