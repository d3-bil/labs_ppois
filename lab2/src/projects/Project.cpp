#include "projects/Project.hpp"

#include <algorithm>

#include "core/Exceptions.hpp"

void Project::start(int day) {
    if (!permit.is_valid(day)) throw InvalidPermitException("Разрешение недействительно");
    started_day = day;
    ++client->projects_count;
}

void Project::spend(double amount) {
    if (spent + amount > budget) throw BudgetExceededException("Бюджет " + name + " превышен");
    spent += amount;
}

void Project::add_building(Building& building) {
    buildings.push_back(&building);
}

bool Project::is_finished() const {
    auto is_building_done = [](const Building* building) { return building->is_finished(); };
    return !buildings.empty() && std::all_of(buildings.begin(), buildings.end(), is_building_done);
}

void Project::check_deadline(int day) const {
    if (day > deadline_day && !is_finished()) throw DeadlineMissedException("Срок проекта " + name + " сорван");
}
