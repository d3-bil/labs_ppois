#pragma once

#include <string>
#include <vector>

#include "projects/Task.hpp"

struct Stage {
    std::string name;
    int order = 0;
    std::vector<Task> tasks;

    void add_task(const Task& task);
    double progress() const;
    bool is_done() const;
};
