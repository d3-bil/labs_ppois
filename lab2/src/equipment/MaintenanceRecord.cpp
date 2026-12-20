#include "equipment/MaintenanceRecord.hpp"

void MaintenanceRecord::perform() {
    equipment->hours_used = 0.0;
    equipment->available = true;
}

bool MaintenanceRecord::is_expensive(double limit) const {
    return cost > limit;
}
