#include "adminpanel.h"
#include "ui_adminpanel.h"

#include "usermanagement.h"
#include "starmanagement.h"

AdminPanel::AdminPanel(IController& c, Galaxy& galaxy,QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::AdminPanel)
    , controller(c)
    , galaxy(galaxy)
{
    ui->setupUi(this);
    connect(ui->b_manage_user, &QPushButton::clicked, this, &AdminPanel::onManageUserClicked);
    connect(ui->b_manage_star, &QPushButton::clicked, this, &AdminPanel::onManageStarClicked);
}

AdminPanel::~AdminPanel()
{
    delete ui;
}

void AdminPanel::onManageUserClicked() {
    //Create manage user panel and then return, is deleted by itself
    UserManagement* temp = new UserManagement(controller);
    temp->show();
}

void AdminPanel::onManageStarClicked() {
    //Create manage star panel and return, it deletes by itself on close
    StarManagement* temp= new StarManagement(controller);
    temp->show();
    /**
     * @author Linus Brehm
     */
    connect(temp,&StarManagement::renderChange,&galaxy,&Galaxy::render);
    connect(temp,&StarManagement::deleteFavorites,this, [this](int id) {
        controller.onStarDelete(id);
    });


}
