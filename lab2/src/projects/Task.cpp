#include "projects/Task.hpp"

#include <algorithm>

#include "core/Exceptions.hpp"

void Task::assign_worker(Worker& worker) {
    worker.assign();
    assigned.push_back(&worker);
}

void Task::advance(int days) {
    if (assigned.empty()) throw WorkerNotAvailableException("На задачу не назначены рабочие");
    progress = std::min(1.0, progress + static_cast<double>(days) / duration_days);
    done = progress >= 1.0;
}

void Task::finish() {
    for (Worker* worker : assigned) worker->release();
    progress = 1.0;
    done = true;
}
