#include "finance/Payment.hpp"

void Payment::execute() {
    payer_account->transfer(*receiver_account, amount);
    if (amount >= invoice->amount) invoice->mark_paid();
}

void Payment::refund() {
    receiver_account->transfer(*payer_account, amount);
    invoice->paid = false;
}
