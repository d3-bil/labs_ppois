#include "projects/Blueprint.hpp"

void Blueprint::approve() {
    approved = true;
}

void Blueprint::revise() {
    ++version;
    approved = false;
}

double Blueprint::volume(double floor_height) const {
    return area * floors * floor_height;
}
