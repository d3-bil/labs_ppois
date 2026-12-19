#pragma once

#include <string>
#include <vector>

#include "projects/Blueprint.hpp"
#include "projects/Stage.hpp"

struct Building {
    std::string name;
    int floors = 1;
    double area = 0.0;
    Blueprint blueprint;
    std::vector<Stage> stages;

    void add_stage(const Stage& stage);
    double total_progress() const;
    bool is_finished() const;
};
