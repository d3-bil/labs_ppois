#include "equipment/ConcreteMixer.hpp"

#include <cmath>

int ConcreteMixer::batches_needed(double volume) const {
    return static_cast<int>(std::ceil(volume / capacity));
}

double ConcreteMixer::mix() {
    ++batches_done;
    return capacity;
}
