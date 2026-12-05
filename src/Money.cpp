#include "Money.h"

Money::Money(long long value) {
    if (value < -MAX || value > MAX)
        throw LimitExceeded("So tien vuot gioi han mo phong");
    vnd = value;
}
Money Money::operator+(Money other) const { return Money(vnd + other.vnd); }
Money Money::operator-(Money other) const { return Money(vnd - other.vnd); }
Money Money::operator*(int factor) const {
    // Chi nhan voi he so nguyen 0..100; du de tinh lai suat.
    if (factor < 0 || factor > 100) throw InvalidOperation("He so khong hop le");
    return Money(vnd * factor);
}
Money Money::roundedDivide(int divisor) const {
    if (divisor <= 0) throw InvalidOperation("Mau so khong hop le");
    long long half = divisor / 2;
    if (vnd < 0) return Money((vnd - half) / divisor);
    return Money((vnd + half) / divisor);
}
std::ostream& operator<<(std::ostream& out, Money money) {
    return out << money.vnd << " VND";
}