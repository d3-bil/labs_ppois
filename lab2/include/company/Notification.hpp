#pragma once

#include <string>

#include "core/Person.hpp"

struct Notification {
    Person* recipient = nullptr;
    std::string text;
    int day = 0;
    bool read = false;

    std::string send() const;
    void mark_read();
};
