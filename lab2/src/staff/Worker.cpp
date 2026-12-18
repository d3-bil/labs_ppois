#include "staff/Worker.hpp"

#include <algorithm>

#include "core/Constants.hpp"
#include "core/Exceptions.hpp"

void Worker::check_rate() const {
    if (hourly_rate < 0) throw InvalidWorkerDataException("Ставка не может быть отрицательной");
}

void Worker::assign() {
    if (busy || !active) throw WorkerNotAvailableException(full_name() + " недоступен");
    busy = true;
}

void Worker::release() {
    busy = false;
}

double Worker::calc_pay(double hours) const {
    double overtime = std::max(0.0, hours - constants::kStandardMonthlyHours);
    double regular = hours - overtime;
    return regular * hourly_rate + overtime * hourly_rate * constants::kOvertimeMultiplier;
}

bool Worker::has_qualification(const std::string& qualification_name, int year) const {
    auto matches = [&](const Qualification& qualification) {
        return qualification.name == qualification_name && qualification.is_valid(year);
    };
    return std::any_of(qualifications.begin(), qualifications.end(), matches);
}
