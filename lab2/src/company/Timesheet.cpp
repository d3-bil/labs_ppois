#include "company/Timesheet.hpp"

#include <algorithm>

#include "core/Exceptions.hpp"

void Timesheet::log(int day, double worked_hours) {
    if (worked_hours < 0 || worked_hours > constants::kHoursPerDay) {
        throw InvalidWorkerDataException("Часов в сутках от 0 до 24");
    }
    hours[day] = worked_hours;
}

double Timesheet::total_hours() const {
    double sum = 0;
    for (const auto& entry : hours) sum += entry.second;
    return sum;
}

double Timesheet::overtime() const {
    double sum = 0;
    for (const auto& entry : hours) sum += std::max(0.0, entry.second - norm_hours);
    return sum;
}
