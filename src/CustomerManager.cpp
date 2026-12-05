#include "CustomerManager.h"
#include "Money.h"

int CustomerManager::addCustomer(const std::string& name, const std::string& phone,
                      const std::string& email) {
    for (const auto& item : customers_)
        if (item.second.phone() == phone) throw InvalidOperation("SDT da ton tai");
    if (customers_.size() >= 10000) throw LimitExceeded("Qua nhieu khach hang");
    int id = static_cast<int>(customers_.size()) + 1;
    customers_.emplace(id, Customer(id, name, phone, email));
    return id;
}
const Customer& CustomerManager::customer(int id) const {
    auto it = customers_.find(id);
    if (it == customers_.end()) throw InvalidOperation("Khong tim thay khach hang");
    return it->second;
}
int CustomerManager::findCustomer(const std::string& phone) const {
    for (const auto& item : customers_)
        if (item.second.phone() == phone) return item.first;
    throw InvalidOperation("Khong tim thay khach hang");
}