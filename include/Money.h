#pragma once
#include <iostream>
#include <stdexcept>

class BankException : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};
class InsufficientFunds : public BankException {
public:
    using BankException::BankException;
};
class LimitExceeded : public BankException {
public:
    using BankException::BankException;
};
class AccountFrozen : public BankException {
public:
    using BankException::BankException;
};
class InvalidOperation : public BankException {
public:
    using BankException::BankException;
};
class StorageError : public BankException {
public:
    using BankException::BankException;
};

class Money {
private:
    long long vnd;
public:
    static const long long MAX = 1000000000000000LL;
    explicit Money(long long value = 0);
    long long value() const { return vnd; }
    Money operator+(Money other) const;
    Money operator-(Money other) const;
    Money operator*(int factor) const;
    Money roundedDivide(int divisor) const;
    bool operator==(Money other) const { return vnd == other.vnd; }
    bool operator!=(Money other) const { return vnd != other.vnd; }
    bool operator<(Money other) const { return vnd < other.vnd; }
    bool operator>(Money other) const { return vnd > other.vnd; }
    bool operator<=(Money other) const { return vnd <= other.vnd; }
    bool operator>=(Money other) const { return vnd >= other.vnd; }
    friend std::ostream& operator<<(std::ostream& out, Money money);
};