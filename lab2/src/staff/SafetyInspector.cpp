#include "staff/SafetyInspector.hpp"

#include "core/Exceptions.hpp"

void SafetyInspector::inspect(const Site& site) {
    ++inspections_done;
    if (!site.is_staffed()) throw SafetyViolationException("На площадке нет рабочих и прораба");
}

IncidentReport SafetyInspector::issue_report(Site& site, const std::string& description, int severity, int day) {
    IncidentReport report;
    report.number = inspections_done;
    report.site = &site;
    report.description = description;
    report.severity = severity;
    report.day = day;
    return report;
}
