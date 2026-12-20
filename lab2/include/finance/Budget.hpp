#pragma once

#include "projects/Project.hpp"

struct Budget {
    Project* project = nullptr;
    double planned = 0.0;
    double allocated = 0.0;

    void allocate(double amount);
    double remaining() const;
    bool is_exceeded() const;
};
