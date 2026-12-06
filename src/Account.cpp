#include "Account.h"

Account::Account(int id, int customerId, Money limit, Money initial)
    : id_(id), customerId_(customerId), balance_(initial), limit_(limit) {
    if (id <= 0 || customerId <= 0 || limit < Money(0) || limit > Money(MAX_BALANCE) ||
        initial < Money(0) || initial > Money(MAX_BALANCE))
        throw InvalidOperation("Tai khoan khong hop le");
}
void Account::checkActive() const {
    if (closed_) throw InvalidOperation("Tai khoan da dong");
    if (frozen_) throw AccountFrozen("Tai khoan dang bi khoa");
}
Money Account::availableWithdrawal() const {
    if (closed() || frozen() || !allowsCashWithdrawal()) return Money(0);
    Money available = balance() + limit() - minimumBalance();
    if (available < Money(0)) return Money(0);
    if (available > Money(MAX_BALANCE)) return Money(MAX_BALANCE);
    return available;
}
Money Account::preview(Money change, bool interestPosting) const {
    checkActive();
    Money next = balance_ + change;
    if (next > Money(MAX_BALANCE) || next < Money(-MAX_BALANCE))
        throw LimitExceeded("So du vuot gioi han mo phong");
    if (type() == AccountType::CREDIT && next > Money(0))
        throw InvalidOperation("Tra no vuot du no tin dung");
    if (type() == AccountType::SAVINGS && next < minimumBalance())
        throw InsufficientFunds("Phai giu so du toi thieu 100000 VND");
    // Lai no co the vuot han muc chi tieu; tra no van duoc phep.
    if (!interestPosting && change < Money(0) && next < Money(0) - limit_) {
        if (limit_ == Money(0)) throw InsufficientFunds("Khong du so du");
        throw LimitExceeded("Vuot han muc tai khoan");
    }
    return next;
}
void Account::checkFreeze(bool frozen) const {
    if (closed_ || frozen_ == frozen) throw InvalidOperation("Trang thai khong hop le");
}
Money Account::previewClose() const {
    checkActive();
    if (balance_ != minimumBalance())
        throw InvalidOperation("Rut het tien ve muc toi thieu/tra het no truoc khi dong");
    return balance_;
}
Money Account::previewDeposit(Money amount) const {
    checkActive();
    if (type() == AccountType::CREDIT || balance_ < Money(0))
        throw InvalidOperation("Hay chon chuc nang tra no");
    return preview(amount);
}
Money Account::previewRepayment(Money amount) const {
    checkActive();
    if (balance_ >= Money(0)) throw InvalidOperation("Tai khoan khong co du no");
    if (amount > Money(0) - balance_) throw InvalidOperation("Tra no vuot du no");
    return preview(amount);
}
void Account::checkPeriod(int period) const {
    if (period != lastPeriod_ + 1 || period > 1000000)
        throw InvalidOperation("Ky lai phai la ky tiep theo");
}
DepositAccount::DepositAccount(int id, int owner, Money limit, int rate, Money initial)
    : Account(id, owner, limit, initial), annualRate_(rate) {}
Money DepositAccount::interest() const {
    if (balance() < Money(0)) return (balance() * 2).roundedDivide(100);
    return (balance() * annualRate_).roundedDivide(1200);
}
SavingsAccount::SavingsAccount(int id, int owner, Money initial)
    : DepositAccount(id, owner, Money(0), 5, initial) {
    if (initial < minimumBalance()) throw InvalidOperation("Tien gui ban dau toi thieu 100000 VND");
}
CheckingAccount::CheckingAccount(int id, int owner, Money initial)
    : DepositAccount(id, owner, Money(2000000), 1, initial) {}
CreditAccount::CreditAccount(int id, int owner)
    : Account(id, owner, Money(5000000)) {}
Money CreditAccount::interest() const {
    return (balance() * 2).roundedDivide(100);
}
std::unique_ptr<Account> AccountFactory::create(AccountType type, int id, int owner, Money initial) {
    if (type == AccountType::SAVINGS) return std::make_unique<SavingsAccount>(id, owner, initial);
    if (type == AccountType::CHECKING) return std::make_unique<CheckingAccount>(id, owner, initial);
    if (type == AccountType::CREDIT && initial == Money(0))
        return std::make_unique<CreditAccount>(id, owner);
    throw InvalidOperation("Loai tai khoan hoac tien gui ban dau khong hop le");
}
const char* accountTypeName(AccountType type) {
    if (type == AccountType::SAVINGS) return "TIET KIEM";
    if (type == AccountType::CHECKING) return "THANH TOAN";
    return "TIN DUNG";
}