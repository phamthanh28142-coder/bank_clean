#include "Card.h"
Card::Card(int id, int accountId) : id_(id), accountId_(accountId) {
    if (id <= 0 || accountId <= 0) throw InvalidOperation("The khong hop le");
}
void Card::checkFreeze(bool frozen) const {
    if (status_ == CardStatus::CLOSED || active() == !frozen)
        throw InvalidOperation("Trang thai khong hop le");
}