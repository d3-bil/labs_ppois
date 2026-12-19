#include "safety/Inspection.hpp"

void Inspection::conduct() {
    inspector->inspect(*project->site);
    passed = true;
}

void Inspection::fail() {
    passed = false;
}
