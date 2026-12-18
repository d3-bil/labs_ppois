#include "projects/Site.hpp"

#include <algorithm>

void Site::add_equipment(Equipment& item) {
    item.reserve();
    equipment.push_back(&item);
}

void Site::remove_equipment(Equipment& item) {
    equipment.erase(std::remove(equipment.begin(), equipment.end(), &item), equipment.end());
    item.return_back();
}

bool Site::is_staffed() const {
    return foreman != nullptr && !foreman->team.empty();
}
