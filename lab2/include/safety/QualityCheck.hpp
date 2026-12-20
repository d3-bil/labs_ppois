#pragma once

#include <string>

#include "core/Constants.hpp"
#include "projects/Building.hpp"

struct QualityCheck {
    Building* building = nullptr;
    double score = 0.0;
    double threshold = constants::kDefaultQualityThreshold;
    int day = 0;

    bool is_acceptable() const;
    std::string evaluate() const;
};
