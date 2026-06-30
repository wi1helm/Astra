#include "account.h"

Account::Account()
    : name(""), role(""), id(0), valid(false) {}

Account::Account(QString name, QString role, unsigned long long int id)
    : name(name), role(role), id(id), valid(true) {}

bool Account::isValid() const { return valid; }

QString Account::getName() const { return name; }

QString Account::getRole() const { return role; }

unsigned long long Account::getID() const { return id; }
