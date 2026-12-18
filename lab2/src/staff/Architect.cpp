#include "staff/Architect.hpp"

#include <algorithm>

#include "core/Exceptions.hpp"

Blueprint Architect::create_blueprint(const std::string& title, double area, int floors) {
    if (area <= 0 || floors <= 0) throw InvalidProjectDataException("Площадь и этажи должны быть > 0");
    Blueprint blueprint;
    blueprint.title = title;
    blueprint.area = area;
    blueprint.floors = floors;
    blueprints.push_back(blueprint);
    return blueprint;
}

void Architect::revise_blueprint(Blueprint& blueprint) {
    blueprint.revise();
}

int Architect::count_approved() const {
    auto is_approved = [](const Blueprint& blueprint) { return blueprint.approved; };
    return static_cast<int>(std::count_if(blueprints.begin(), blueprints.end(), is_approved));
}
