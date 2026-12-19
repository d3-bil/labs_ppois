#include "staff/Subcontractor.hpp"

#include "core/Constants.hpp"
#include "core/Exceptions.hpp"

double Subcontractor::cost_for(int days) const {
    return rate_per_day * days;
}

void Subcontractor::book(int days) {
    if (booked_days + days > constants::kMaxBookedDays) throw WorkerNotAvailableException(name + " занят");
    booked_days += days;
}

int Subcontractor::free_days() const {
    return constants::kMaxBookedDays - booked_days;
}
