#pragma once
#include "Money.h"

enum class CardStatus { ACTIVE, FROZEN, CLOSED };

class Card {
private:
    int id_, accountId_;
    CardStatus status_ = CardStatus::ACTIVE;
    friend class Bank;
    void checkFreeze(bool frozen) const;
    void setFrozen(bool frozen) { status_ = frozen ? CardStatus::FROZEN : CardStatus::ACTIVE; }
    void close() { status_ = CardStatus::CLOSED; }
public:
    Card(int id, int accountId);
    int id() const { return id_; }
    int accountId() const { return accountId_; }
    CardStatus status() const { return status_; }
    bool active() const { return status_ == CardStatus::ACTIVE; }
};