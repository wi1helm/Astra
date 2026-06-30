#ifndef ADMINPANEL_H
#define ADMINPANEL_H

#include <QWidget>
#include "galaxy.h"
#include "controller.h"

namespace Ui {
class AdminPanel;
}

/**
 * @brief The adminPanel class is the first interaction on what admin functions to use
 * @authors Felicia Johansson & Andreas Claesson
 */
class AdminPanel : public QWidget
{
    Q_OBJECT

public:
    explicit AdminPanel(IController& controller, Galaxy& galaxy, QWidget *parent = nullptr);
    ~AdminPanel();

private:
    Ui::AdminPanel *ui;
    IController& controller;
    Galaxy& galaxy;

private slots:
    /**
     * @brief onManageUserClicked Opens the user management panel with QA_DeleteOnClose so it doesn't leak memory
     */
    void onManageUserClicked();
    /**
     * @brief onManageStarClicked Opens the star management panel with QA_DeleteOnClose so it doesn't leak memory
     */
    void onManageStarClicked();
};

#endif // ADMINPANEL_H
