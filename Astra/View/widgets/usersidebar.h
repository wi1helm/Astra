#ifndef SIDEBAR_H
#define SIDEBAR_H

#include <QWidget>
#include <QLayout>
#include "controller.h"
#include "user/userwidget.h"

class UserSidebar : public QWidget{
Q_OBJECT

public:
    explicit UserSidebar(Controller &controller, Galaxy& g, QWidget *parent = nullptr);

    UserWidget* getUserWidget();

public slots:
    void toggle();

private:

    void createUserSidebar(Controller &controller);
    QVBoxLayout* layout;
    UserWidget* userWidget;
    Galaxy& galaxy;

};

#endif // SIDEBAR_H
