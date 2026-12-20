#include "materials/MaterialDelivery.hpp"

bool MaterialDelivery::is_complete() const {
    return delivered_qty >= order->quantity;
}

void MaterialDelivery::unload() {
    warehouse->receive(order->material, delivered_qty);
    if (is_complete()) order->mark_delivered();
}
