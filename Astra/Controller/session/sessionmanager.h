#ifndef SESSIONMANAGER_H
#define SESSIONMANAGER_H

#include "account.h"
#include "data/database/idatabase.h"
#include "objects/star.h"
#include <QString>
#include "constants.h"
/**
 * @brief SessionManager manages accounts, roles and what user is currently active
 */
class StarManager; // forward declaration

class SessionManager : public QObject
{
    Q_OBJECT

public:
    SessionManager(IDataBase* database, StarManager* starManager, QObject* parent = nullptr);
    ~SessionManager();

    bool setup();
    void init();

    bool signup(QString username, QString password);
    bool login(QString username, QString password);
    void logout();
    /**
     * @brief changePassword Changes the password in the database, becomes password for username at next login
     * @param id
     * @param password
     * @return
     * @author Andreas Claesson
     */
    bool changePassword(unsigned long long int id, const QString &password);
    bool changeRole(const QString& username, const QString& rolename);

    bool addAccount(const QString& username, const QString& password, const QString& salt, const QString& role = Accounts::Role::User, const QString& ignore = "");
    bool removeAccount(unsigned long long int id);

    Account getAccount(const QString& username);
    /**
    * @brief Always returns the currently active account.
    * If no user is logged in, returns Guest account.
    */
    Account* getCurrentAccount();

    /**
     * @author Linus Brehm
     * @brief Returns the database variable
     */
    IDataBase* getDatabase();

    /**
     * @brief Returns all favourite stars for an account
     */
    QList<Star*> favourites(const Account& account);

    /**
     * @brief Adds a star to account favourites
     */
    bool addFavourite(const Account& account, Star* star);

    /**
     * @brief Removes a star from account favourites
     */
    bool removeFavourite(const Account& account, Star* star);

    /**
     * @brief Check if a star is favourited
     */
    bool isFavourite(const Account& account, Star* star);
    /**
     * @brief userExists makes sure the user exists in the database
     * @param username The name of the user
     * @return Returns true if a user exists and false otherwise
     * @author Andreas Claesson
     */
    bool userExists(const QString& username);
    /**
     * @brief userExists makes sure the user exists in the database
     * @param id The id of the user in the database
     * @return Returns true if the user exists, false otherwise
     * @author Andreas Claesson
     */
    bool userExists(unsigned long long int id);
    /**
     * @brief removeDatabaseRow removes a row from the database in the specified tanle
     * @param id The ID of the row being deleted
     * @param table The tablename as a QString
     * @return returns true if it succseeded and false if failed
     * @author Andreas Claesson
     */
    bool removeDatabaseRow(unsigned long long int id, const QString& table);

private:
    Account* currentAccount;
    IDataBase* database;

    StarManager* starManager;

    QVector<QString> getRawAccount(const QString& username);
signals:
    void ready();
};

#endif // SESSIONMANAGER_H
