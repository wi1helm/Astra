#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <QString>

/**
 * @brief Lightweight data model for a user account.
 * No database logic, no ownership, no side effects.
 */
class Account
{
public:
    Account();
    Account(QString name, QString role, unsigned long long int id = 0);
    ~Account() = default;

    /**
     * @brief Returns true if this account represents a real DB account
     */
    bool isValid() const;

    QString getName() const;
    QString getRole() const;
    unsigned long long int getID() const;

private:
    QString name;
    QString role;
    unsigned long long int id;

    bool valid = false;
};

#endif // ACCOUNT_H
