#pragma once

#include <string>
#include <vector>

#include "projects/Blueprint.hpp"
#include "staff/Employee.hpp"

struct Architect : Employee {
    std::string style;
    std::vector<Blueprint> blueprints;

    Blueprint create_blueprint(const std::string& title, double area, int floors);
    void revise_blueprint(Blueprint& blueprint);
    int count_approved() const;
};
