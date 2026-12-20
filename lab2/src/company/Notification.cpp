#include "company/Notification.hpp"

std::string Notification::send() const {
    return "Для " + recipient->full_name() + ": " + text;
}

void Notification::mark_read() {
    read = true;
}
