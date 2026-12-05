#pragma once
#include <string>

class Customer {
private:
    int id_;
    std::string name_, phone_, email_;
public:
    Customer(int id, const std::string& name, const std::string& phone,
             const std::string& email);
    int id() const { return id_; }
    const std::string& name() const { return name_; }
    const std::string& phone() const { return phone_; }
    const std::string& email() const { return email_; }
};