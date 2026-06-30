#ifndef USERWIDGET_H
#define USERWIDGET_H

#include <QWidget>
#include "controller.h"
#include "../View/widgets/admin/adminpanel.h"
#include "widgets/search/results.h"
#include "galaxy.h"
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTextEdit>
#include <QVBoxLayout>

namespace Ui {
class UserWidget;
}
// This widget is used for normal users that are logged in.
class UserWidget : public QWidget
{
    Q_OBJECT
    friend class TestWidgetUI;
public:
    explicit UserWidget(IController& c, Galaxy& g, QWidget *parent = nullptr);
    ~UserWidget();

private:
    IController* c;
    Galaxy& galaxyref;

    QLabel* titleLabel;
    QLabel *statusDot;


    QLineEdit* usernameInput;
    QLineEdit* passwordInput;


    QPushButton* loginButton;
    QPushButton* signupButton;
    QPushButton* logoutButton;
    QPushButton* adminButton;
    QPushButton* favouritesButton;

    QTextEdit* errorBox;

    void buildUI();
    void applyStyle();
    void setMessage(const QString& msg, bool success = false);

signals:
    void loggedOut();
    void loggedIn();

private slots:
    //insert buttonpresses

    /**
     * @brief onpb_loginButtonClicked Logs the user in with the username and password in the te_usr_input and te_psw_input
     * @details Hides buttons login, signup and shows adminpanel button if the user is an admin
     */
    void on_b_login_clicked();
    /**
     * @brief onpb_signupButtonClicked first signs up the user and then tries to login the user using te_usr_input and te_psw_input
     */
    void on_b_singup_clicked();
    /**
     * @brief onpb_adminpanelButtonClicked Opens the adminpanel UI when clicked
     */
    void on_b_admin_clicked();
    /**
     * @brief onpb_logoutButtonClicked first logs out the user via the controller, then logs in the Guest user
     * @details Hides logout button as well as adminpanel button, shows signup and login button
     */
    void on_b_logout_clicked();
    /**
     * @brief on_b_favourites_clicked Shows favourites that the user has
     */
    void on_b_favourites_clicked();



};

#endif // USERWIDGET_H
