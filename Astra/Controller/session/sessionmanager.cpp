#include "sessionmanager.h"
#include "../data/starmanager.h"
#include "data/database/encryption.h"
#include "constants.h"
#include <QtConcurrent>
#include <QDebug>

SessionManager::SessionManager(IDataBase* database, StarManager* starManager, QObject* parent)
    : QObject{parent},
    database(database),
    starManager(starManager)
{
    currentAccount = nullptr;
}

SessionManager::~SessionManager() {
    if(currentAccount)
        delete currentAccount;
}

bool SessionManager::setup() {
    // Account table (ROLE IS STRING NOW)
    bool success = database->execute(
        QString(
            "CREATE TABLE IF NOT EXISTS %1 ("
            "%2 INTEGER PRIMARY KEY, "
            "%3 TEXT UNIQUE NOT NULL, "
            "%4 TEXT NOT NULL, "
            "%5 TEXT NOT NULL, "
            "%6 TEXT NOT NULL)"
            )
            .arg(Accounts::Table::Account,
            Accounts::Col::ID,
            Accounts::Col::Username,
            Accounts::Col::Password,
            Accounts::Col::Role)
            .arg(Accounts::Col::Salt)
        );

    if (!success) {
        qDebug() << "Failed to create Account table";
        return false;
    }

    // Favourite table
    success = database->execute(
        QString(
            "CREATE TABLE IF NOT EXISTS %1 ("
            "%2 INTEGER, "
            "%3 INTEGER, "
            "FOREIGN KEY(%2) REFERENCES %4(%5) ON DELETE CASCADE, "
            "FOREIGN KEY(%3) REFERENCES %6(%5) ON DELETE CASCADE, "
            "PRIMARY KEY(%2, %3))"
            )
            .arg(Accounts::Table::Favourite,
            Accounts::Col::UserID,
            Accounts::Col::StarID,
            Accounts::Table::Account,
            Accounts::Col::ID)
            .arg(Stars::Table::Star)
        );

    if (!success) {
        qDebug() << "Failed to create Favourite table";
        return false;
    }

    // Seed admin
    QString salt = cryptic::saltgenerator();

    QString columns = QString("INSERT OR IGNORE INTO %1 (%2, %3, %4, %5) ").arg(Accounts::Table::Account, Accounts::Col::Username, Accounts::Col::Password, Accounts::Col::Role, Accounts::Col::Salt);

    QString values = QString("VALUES ('%6', '%7', '%8', '%9')").arg(Accounts::Admin::Username, cryptic::hashpassword(Accounts::Admin::Password, salt), Accounts::Role::Admin, salt);

    QString query = columns.append(values);

    database->execute(query);

    return true;
}

void SessionManager::init() {
    if (!setup()) {
        qDebug() << "Setup failed";
        return;
    }
/*
    (void) QtConcurrent::run([this]() {
        if (!login("Guest", "1234")) {
            qDebug() << "Guest login failed";
            return;
        }

        QMetaObject::invokeMethod(this, [this]() {
            emit ready();
        }, Qt::QueuedConnection);
    });
*/
}

bool SessionManager::signup(QString username, QString password) {
    QString salt = cryptic::saltgenerator();

    return addAccount(
        username,
        cryptic::hashpassword(password, salt),
        salt
        );
}

bool SessionManager::login(QString username, QString password) {
    //Ensure no double login can happen
    if(currentAccount) {
        qDebug() << "Account is not null";
        qDebug() << "What is account? " << currentAccount;
        return false;
    }

    auto result = database->searchTable(
        Accounts::Table::Account,
        {
            Accounts::Col::ID,
            Accounts::Col::Username,
            Accounts::Col::Password,
            Accounts::Col::Role,
            Accounts::Col::Salt
        },
        QString("WHERE %1 = '%2'")
            .arg(Accounts::Col::Username,
            username)
        );

    if (result.isEmpty() || result[0].isEmpty())
        return false;

    auto& row = result[0];

    unsigned long long id = row[0].toULongLong();
    QString storedPassword = row[2];
    QString role = row[3];
    QString salt = row[4];

    if (storedPassword != cryptic::hashpassword(password, salt))
        return false;

    currentAccount = new Account(username, role, id);
    return true;
}

void SessionManager::logout() {
    //Ensure no double delete if Logout is pressed at startup, since that is the only time the logout button should exist we are in a logged out state
    if(!currentAccount) {
        return;
    }
    delete currentAccount;
    currentAccount = nullptr;
}

bool SessionManager::addAccount(const QString& username, const QString& password, const QString& salt, const QString& role, const QString&) {
    return database->execute(
        QString(
            "INSERT INTO %1 (%2, %3, %4, %5) "
            "VALUES ('%6', '%7', '%8', '%9')"
            )
            .arg(Accounts::Table::Account,
            Accounts::Col::Username,
            Accounts::Col::Password,
            Accounts::Col::Role,
            Accounts::Col::Salt,
            username,
            password,
            role.isEmpty() ? Accounts::Role::User : role,
            salt)
        );
}

Account SessionManager::getAccount(const QString& username) {
    auto result = database->searchTable(
        Accounts::Table::Account,
        {
            Accounts::Col::ID,
            Accounts::Col::Username,
            Accounts::Col::Password,
            Accounts::Col::Role,
            Accounts::Col::Salt
        },
        QString("WHERE %1 = '%2'").arg(Accounts::Col::Username, username));

    if (result.isEmpty() || result[0].isEmpty())
        return Account();

    auto& row = result[0];

    const long long id = row[0].toULongLong();
    const QString name = row[1];
    const QString role = row[3];

    return Account(name, role, id);
}

Account* SessionManager::getCurrentAccount() {
    return currentAccount;
}

IDataBase* SessionManager::getDatabase(){
    return database;
}

QList<Star*> SessionManager::favourites(const Account& account)
{
    QList<Star*> stars;

    auto result = database->searchTable(
        Accounts::Table::Favourite,
        { Accounts::Col::StarID },
        QString("WHERE %1 = %2")
            .arg(Accounts::Col::UserID)
            .arg(account.getID())
        );

    for (const auto& row : result)
    {
        unsigned long long starID = row[0].toULongLong();
        Star* star = starManager->getById().value(starID, nullptr);

        if (star)
            stars.append(star);
    }

    return stars;
}

bool SessionManager::addFavourite(const Account& account, Star* star) {
    if (!star) return false;

    unsigned long long starID = star->getId();

    if (starID == (unsigned long long)-1)
        return false;

    return database->execute(
        QString("INSERT INTO %1 (%2, %3) VALUES (%4, %5)")
            .arg(Accounts::Table::Favourite,
            Accounts::Col::UserID,
            Accounts::Col::StarID,
            QString::number(account.getID()),
            QString::number(starID))
        );
}

bool SessionManager::removeFavourite(const Account& account, Star* star) {
    if (!star) return false;

    unsigned long long starID = star->getId();

    qDebug() << "StarID to delete: " << starID;

    if (starID == (unsigned long long)-1)
        return false;

    return database->execute(
        QString("DELETE FROM %1 WHERE %2 = %3 AND %4 = %5")
            .arg(Accounts::Table::Favourite,
            Accounts::Col::UserID,
            QString::number(account.getID()),
            Accounts::Col::StarID,
            QString::number(starID))
        );
}

bool SessionManager::isFavourite(const Account& account, Star* star)
{
    if (!star) return false;

    unsigned long long starID = star->getId();

    if (starID == (unsigned long long)-1) return false;

    auto result = database->searchTable(
        Accounts::Table::Favourite,
        { Accounts::Col::StarID },
        QString("%1 = %2 AND %3 = %4")
            .arg(Accounts::Col::UserID)
            .arg(account.getID())
            .arg(Accounts::Col::StarID)
            .arg(starID)
        );

    return !result.isEmpty();
}

bool SessionManager::userExists(const QString& username) {
    QString specstring = QString("Where %1 = '%2'").arg(Accounts::Col::Username, username);
    QVector<QVector<QString>> check = database->searchTable(Accounts::Table::Account, QVector<QString>{Accounts::Col::Username}, specstring);
    if(check.size() > 0)
        return true;
    return false;
}

bool SessionManager::userExists(unsigned long long int id) {
    QString specstring = QString("Where %1 = %2").arg(Accounts::Col::ID, QString::number(id));
    QVector<QVector<QString>> check = database->searchTable(Accounts::Table::Account, QVector<QString>{Accounts::Col::Username}, specstring);
    if(check.size() > 0)
        return true;
    return false;
}

bool SessionManager::removeDatabaseRow(unsigned long long id, const QString &table) {
    QString query = QString("DELETE FROM %1 WHERE %2 = %3").arg(table, Accounts::Col::ID, QString::number(id));

    return database->execute(query);
}

bool SessionManager::changePassword(unsigned long long int id, const QString &password){
    //Make sure user exists in the database before
    if(!userExists(id)) {
        qDebug() << "{change password} User does not exist in database";
        return false;
    }
    QString new_salt = cryptic::saltgenerator();
    QString query = QString("UPDATE %1 "
                            "SET %2 = '%3', "
                            "%4 = '%5' "
                            "WHERE %6 = %7")
                        .arg(Accounts::Table::Account,
                             Accounts::Col::Password,
                             cryptic::hashpassword(password, new_salt),
                             Accounts::Col::Salt,
                             new_salt,
                             Accounts::Col::ID,
                             QString::number(id));

    qDebug() << "Query: " << query;
    return database->execute(query);
}

bool SessionManager::changeRole(const QString& username, const QString& rolename) {
    //Ensure user exists in the database
    if(!userExists(username)) {
        qDebug() << "User does not exist in database";
        return false;
    }
    //Admin needed to change role, will not add nullptr check
    if(currentAccount->getName() == username) {
        //Cannot delete own account
        return false;
    }
    QString query = QString("UPDATE %1 "
                            "SET %2 = '%3' "
                            "WHERE %4 = '%5'")
                        .arg(Accounts::Table::Account,
                        Accounts::Col::Role,
                        rolename,
                        Accounts::Col::Username,
                        username);
    qDebug() << "Query: " << query;
    return database->execute(query);
}

bool SessionManager::removeAccount(unsigned long long int id) {
    //Ensure user exists and can be deleted
    if(!userExists(id)) {
        qDebug() << "{rm Account} User does not exist in database";
        return false;
    }
    //Safeguard to not delete last admin
    if(currentAccount->getID() == id) {
        qDebug() << "Admin tries to delete themselves";
        return false;
    }
    //Delete the account
    return removeDatabaseRow(id, Accounts::Table::Account);
}
