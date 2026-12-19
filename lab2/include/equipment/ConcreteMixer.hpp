#pragma once

#include "equipment/Equipment.hpp"

struct ConcreteMixer : Equipment {
    double capacity = 1.0;
    int batches_done = 0;

    int batches_needed(double volume) const;
    double mix();
};
