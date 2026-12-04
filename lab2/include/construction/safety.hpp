#pragma once
/// Безопасность, качество, гарантия.
#include <algorithm>
#include <string>
#include <vector>
#include "constants.hpp"
#include "exceptions.hpp"
#include "finance.hpp"
#include "people.hpp"
#include "projects.hpp"

namespace construction {

struct SafetyTraining {
    std::string topic;
    int day = 0;
    double duration_hours = 0.0;
    std::vector<Worker*> participants;

    bool is_attended(const Worker& worker) const {
        return std::find(participants.begin(), participants.end(), &worker) != participants.end();
    }
    void enroll(Worker& worker) {
        if (!is_attended(worker)) participants.push_back(&worker);
    }
};

struct Insurance {
    std::string policy_number;
    double coverage = 0.0;
    double premium = 0.0;
    int valid_until = 0;
    Project* project = nullptr;

    bool is_active(int day) const { return day <= valid_until; }
    double claim(double amount, int day) const {
        if (!is_active(day)) throw SafetyViolationException("Страховка не действует");
        return std::min(amount, coverage);
    }
    void renew(int days) { valid_until += days; }
};

struct IncidentReport {
    int number = 0;
    Site* site = nullptr;
    std::string description;
    int severity = 1;
    int day = 0;
    Worker* injured = nullptr;

    bool is_serious() const { return severity >= constants::kSeriousSeverity; }
    void escalate() { severity = std::min(constants::kMaxSeverity, severity + 1); }
    bool has_victim() const { return injured != nullptr; }
};

struct SafetyInspector : Employee {
    std::string certificate;
    int inspections_done = 0;

    void inspect(const Site& site) {
        ++inspections_done;
        if (!site.is_staffed()) throw SafetyViolationException("На площадке нет рабочих и прораба");
    }
    IncidentReport issue_report(Site& site, const std::string& description, int severity, int day) {
        IncidentReport report;
        report.number = inspections_done;
        report.site = &site;
        report.description = description;
        report.severity = severity;
        report.day = day;
        return report;
    }
};

struct Inspection {
    Project* project = nullptr;
    SafetyInspector* inspector = nullptr;
    int day = 0;
    bool passed = false;

    void conduct() {
        inspector->inspect(*project->site);
        passed = true;
    }
    void fail() { passed = false; }
};

struct QualityCheck {
    Building* building = nullptr;
    double score = 0.0;
    double threshold = constants::kDefaultQualityThreshold;
    int day = 0;

    bool is_acceptable() const { return score >= threshold; }
    std::string evaluate() const { return is_acceptable() ? "OK" : "FAIL"; }
};

struct Warranty {
    Project* project = nullptr;
    int years = 1;
    int start_day = 0;
    std::vector<std::string> covered_items;

    bool is_valid(int day) const { return day <= start_day + years * constants::kDaysPerYear; }
    void extend(int extra_years) { years += extra_years; }
    bool covers(const std::string& item) const {
        return std::find(covered_items.begin(), covered_items.end(), item) != covered_items.end();
    }
};

}  // namespace construction
