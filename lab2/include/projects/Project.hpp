#pragma once

#include <optional>
#include <string>
#include <vector>

#include "customer/Client.hpp"
#include "projects/Building.hpp"
#include "projects/Permit.hpp"
#include "projects/Site.hpp"

struct Project {
    std::string name;
    Client* client = nullptr;
    Site* site = nullptr;
    Permit permit;
    double budget = 0.0;
    int deadline_day = 0;
    double spent = 0.0;
    std::optional<int> started_day;
    std::vector<Building*> buildings;

    void start(int day);
    void spend(double amount);
    void add_building(Building& building);
    bool is_finished() const;
    void check_deadline(int day) const;
};
