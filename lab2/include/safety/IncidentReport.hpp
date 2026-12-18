#pragma once

#include <string>

#include "projects/Site.hpp"
#include "staff/Worker.hpp"

struct IncidentReport {
    int number = 0;
    Site* site = nullptr;
    std::string description;
    int severity = 1;
    int day = 0;
    Worker* injured = nullptr;

    bool is_serious() const;
    void escalate();
    bool has_victim() const;
};
