#include "Customer.h"
#include "Money.h"

Customer::Customer(int id, const std::string& name, const std::string& phone,
                   const std::string& email)
    : id_(id), name_(name), phone_(phone), email_(email) {
    if (id <= 0 || name.find_first_not_of(" \t") == std::string::npos ||
        name.find_first_of("|\r\n\t") != std::string::npos)
        throw InvalidOperation("Ten khach hang khong hop le");
    if (phone.size() != 10 || phone[0] != '0' ||
        phone.find_first_not_of("0123456789") != std::string::npos)
        throw InvalidOperation("SDT phai co 10 chu so va bat dau bang 0");
    if (!email.empty()) {
        auto at = email.find('@');
        if (email.find_first_of(" |\t\r\n") != std::string::npos ||
            at == std::string::npos || at == 0 || at + 1 == email.size() ||
            email.find('@', at + 1) != std::string::npos ||
            email.find('.', at + 2) == std::string::npos || email.back() == '.')
            throw InvalidOperation("Email khong hop le");
    }
}