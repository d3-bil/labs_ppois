#include "projects/Building.hpp"

#include <algorithm>

void Building::add_stage(const Stage& stage) {
    stages.push_back(stage);
    auto by_order = [](const Stage& left, const Stage& right) { return left.order < right.order; };
    std::sort(stages.begin(), stages.end(), by_order);
}

double Building::total_progress() const {
    if (stages.empty()) return 0.0;
    double sum = 0;
    for (const Stage& stage : stages) sum += stage.progress();
    return sum / stages.size();
}

bool Building::is_finished() const {
    auto is_stage_done = [](const Stage& stage) { return stage.is_done(); };
    return !stages.empty() && std::all_of(stages.begin(), stages.end(), is_stage_done);
}
