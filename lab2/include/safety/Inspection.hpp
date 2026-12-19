#pragma once

#include "projects/Project.hpp"
#include "staff/SafetyInspector.hpp"

struct Inspection {
    Project* project = nullptr;
    SafetyInspector* inspector = nullptr;
    int day = 0;
    bool passed = false;

    void conduct();
    void fail();
};
