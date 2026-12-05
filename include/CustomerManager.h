#pragma once
#include "Customer.h"
#include <map>

class CustomerManager {
private:
    std::map<int, Customer> customers_;
public:
    int addCustomer(const std::string& name, const std::string& phone,
                    const std::string& email = "");
    const Customer& customer(int id) const;
    int findCustomer(const std::string& phone) const;
    const std::map<int, Customer>& all() const { return customers_; }
};