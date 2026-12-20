#pragma once

#include "core/Person.hpp"

struct Client : Person {
    int client_id = 0;
    double balance = 0.0;
    int projects_count = 0;

    void deposit(double amount);
    void pay(double amount);
    bool is_vip() const;
};
