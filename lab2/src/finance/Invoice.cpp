#include "finance/Invoice.hpp"

#include <algorithm>

bool Invoice::is_overdue(int day) const {
    return !paid && day > due_day;
}

void Invoice::mark_paid() {
    paid = true;
}

double Invoice::with_penalty(int day) const {
    return amount + contract->penalty(std::max(0, day - due_day));
}
