#include "safety/IncidentReport.hpp"

#include <algorithm>

#include "core/Constants.hpp"

bool IncidentReport::is_serious() const {
    return severity >= constants::kSeriousSeverity;
}

void IncidentReport::escalate() {
    severity = std::min(constants::kMaxSeverity, severity + 1);
}

bool IncidentReport::has_victim() const {
    return injured != nullptr;
}
