#ifndef USERMANAGEMENT_H
#define USERMANAGEMENT_H

#include <QWidget>
#include "controller.h"

namespace Ui {
class UserManagement;
}

class UserManagement : public QWidget
{
    Q_OBJECT

public:
    explicit UserManagement(IController& controller, bool deleteOnClose = true, QWidget *parent = nullptr);
    ~UserManagement();

private:
    Ui::UserManagement *ui;
    IController& controller;
private slots:
    /**
     * @brief getUserInfoClicked This sets the fields in the adminhelppanel manage user to the data of the selected user
     */
    void getUserInfoClicked();
    /**
     * @brief deleteUserClicked This will delete the user from the database
     */
    void deleteUserClicked();
    /**
     * @brief changePasswordClicked This will set a new password in the database
     */
    void changePasswordClicked();
    /**
     * @brief changeRoleClicked This will change the role to whatever is in the dropdown menu
     */
    void changeRoleClicked();
    /**
     * @brief deleteFavouriteClicked Deletes a users favourite stars by ID or name, with ID being prioritized.
     * @author Andreas Claesson
     */
    void deleteFavouriteClicked();
};

#endif // USERMANAGEMENT_H
