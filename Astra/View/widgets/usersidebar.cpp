#include "usersidebar.h"

UserSidebar::UserSidebar(Controller &controller, Galaxy& g, QWidget *parent)
    : QWidget{parent}
    , galaxy(g)
{
    this->layout = new QVBoxLayout(this);
    this->layout->setContentsMargins(0, 0, 0, 0);
    //createUserSidebar(controller);
    this->hide();

    // Bör vara typ hidden i början men det löser vi sen
    createUserSidebar(controller);
}

//OBS! parent needs to be galaxy here or there willl be errors, Probably should make galaxy explicit
void UserSidebar::createUserSidebar(Controller &controller) {
    this->userWidget = new UserWidget(controller, galaxy, this);
    this->layout->addWidget(this->userWidget);

}

void UserSidebar::toggle(){
    setVisible(!isVisible());
}

UserWidget* UserSidebar::getUserWidget() {
    return this->userWidget;
}
