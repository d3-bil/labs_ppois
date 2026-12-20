#include "staff/Foreman.hpp"

#include <algorithm>

void Foreman::add_worker(Worker& worker) {
    worker.assign();
    team.push_back(&worker);
}

void Foreman::remove_worker(Worker& worker) {
    team.erase(std::remove(team.begin(), team.end(), &worker), team.end());
    worker.release();
}

double Foreman::team_payroll(double hours) const {
    double sum = 0;
    for (const Worker* member : team) sum += member->calc_pay(hours);
    return sum * (1 + bonus_rate);
}
