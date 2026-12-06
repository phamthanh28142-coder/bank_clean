#pragma once
#include "Money.h"
#include <memory>

enum class AccountType { SAVINGS = 1, CHECKING, CREDIT };

class Bank;
class Account {
private:
    int id_, customerId_;
    Money balance_;
    Money limit_;
    bool frozen_ = false, closed_ = false;
    int lastPeriod_ = 0;
    friend class Bank;
    void setBalance(Money next) { balance_ = next; }
    void setFrozen(bool frozen) { frozen_ = frozen; }
    void setPeriod(int period) { lastPeriod_ = period; }
    void finishClose() { balance_ = Money(0); closed_ = true; }
    void checkFreeze(bool frozen) const;
    Money previewClose() const;
    Money previewDeposit(Money amount) const;
    Money previewRepayment(Money amount) const;
    void checkPeriod(int period) const;
protected:
    Account(int id, int customerId, Money limit, Money initial = Money(0));
public:
    static constexpr long long MAX_BALANCE = 1000000000000LL;
    virtual ~Account() = default;
    int id() const { return id_; }
    int customerId() const { return customerId_; }
    Money balance() const { return balance_; }
    Money limit() const { return limit_; }
    bool frozen() const { return frozen_; }
    bool closed() const { return closed_; }
    int lastPeriod() const { return lastPeriod_; }
    virtual AccountType type() const = 0;
    virtual Money interest() const = 0;
    virtual Money minimumBalance() const { return Money(0); }
    virtual Money monthlyFee() const { return Money(0); }
    virtual bool allowsCard() const { return false; }
    virtual bool allowsTransfer() const { return true; }
    virtual bool allowsCashWithdrawal() const { return true; }
    Money availableWithdrawal() const;
    void checkActive() const;
    Money preview(Money change, bool interestPosting = false) const;
};

class DepositAccount : public Account {
private:
    int annualRate_;
protected:
    DepositAccount(int id, int owner, Money limit, int rate, Money initial);
public:
    Money interest() const override;
};
class SavingsAccount : public DepositAccount {
public:
    SavingsAccount(int id, int owner, Money initial);
    AccountType type() const override { return AccountType::SAVINGS; }
    Money minimumBalance() const override { return Money(100000); }
};
class CheckingAccount : public DepositAccount {
public:
    CheckingAccount(int id, int owner, Money initial = Money(0));
    AccountType type() const override { return AccountType::CHECKING; }
    Money monthlyFee() const override { return Money(10000); }
    bool allowsCard() const override { return true; }
};
class CreditAccount : public Account {
public:
    CreditAccount(int id, int owner);
    AccountType type() const override { return AccountType::CREDIT; }
    Money interest() const override;
    bool allowsCard() const override { return true; }
    bool allowsTransfer() const override { return false; }
    bool allowsCashWithdrawal() const override { return false; }
};
class AccountFactory {
public:
    static std::unique_ptr<Account> create(AccountType type, int id, int owner, Money initial = Money(0));
};
const char* accountTypeName(AccountType type);