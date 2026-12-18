#include "projects/Stage.hpp"

#include <algorithm>

void Stage::add_task(const Task& task) {
    tasks.push_back(task);
}

double Stage::progress() const {
    if (tasks.empty()) return 0.0;
    double sum = 0;
    for (const Task& task : tasks) sum += task.progress;
    return sum / tasks.size();
}

bool Stage::is_done() const {
    auto is_task_done = [](const Task& task) { return task.done; };
    return !tasks.empty() && std::all_of(tasks.begin(), tasks.end(), is_task_done);
}
