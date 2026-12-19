#include "safety/QualityCheck.hpp"

bool QualityCheck::is_acceptable() const {
    return score >= threshold;
}

std::string QualityCheck::evaluate() const {
    return is_acceptable() ? "OK" : "FAIL";
}
