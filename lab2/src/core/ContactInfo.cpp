#include "core/ContactInfo.hpp"

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <map>

#include "core/Constants.hpp"
#include "core/Exceptions.hpp"

bool ContactInfo::is_valid_email() const {
    std::size_t at_position = email.find('@');
    return at_position != std::string::npos && email.find('.', at_position) != std::string::npos;
}

void ContactInfo::update_phone(const std::string& new_phone) {
    std::string digits = new_phone;
    if (!digits.empty() && digits.front() == constants::kPlusSign) digits.erase(0, 1);
    auto is_digit = [](unsigned char symbol) { return std::isdigit(symbol) != 0; };
    bool valid = digits.size() >= constants::kMinPhoneDigits && std::all_of(digits.begin(), digits.end(), is_digit);
    if (!valid) throw InvalidWorkerDataException("Некорректный номер телефона");
    phone = new_phone;
}

void ContactInfo::move(const Address& new_address) {
    address = new_address;
}
