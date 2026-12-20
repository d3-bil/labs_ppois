#include "company/WorkSchedule.hpp"

void WorkSchedule::add_shift(int day, Worker& worker) {
    shifts[day].push_back(&worker);
}

std::vector<Worker*> WorkSchedule::workers_on(int day) const {
    auto found = shifts.find(day);
    if (found == shifts.end()) return {};
    return found->second;
}

double WorkSchedule::total_hours() const {
    double shift_count = 0;
    for (const auto& entry : shifts) shift_count += entry.second.size();
    return shift_count * hours_per_day;
}
