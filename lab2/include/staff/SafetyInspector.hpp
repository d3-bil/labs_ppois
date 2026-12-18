#pragma once

#include <string>

#include "projects/Site.hpp"
#include "safety/IncidentReport.hpp"
#include "staff/Employee.hpp"

struct SafetyInspector : Employee {
    std::string certificate;
    int inspections_done = 0;

    void inspect(const Site& site);
    IncidentReport issue_report(Site& site, const std::string& description, int severity, int day);
};
