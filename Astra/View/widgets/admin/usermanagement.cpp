#include "usermanagement.h"
#include "ui_usermanagement.h"
#include "data/database/encryption.h"

/**
* @author Wilhelm (gjorde små förbättringar vet inte vem som gjort resterande kod)
*/


UserManagement::UserManagement(IController& controller, bool deleteOnClose, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::UserManagement)
    , controller(controller)
{
    ui->setupUi(this);
    if(deleteOnClose) {
        this->setAttribute(Qt::WA_DeleteOnClose);
    }

    connect(ui->b_delete_acc, &QPushButton::clicked, this, &UserManagement::deleteUserClicked);
    connect(ui->b_change_psw, &QPushButton::clicked, this, &UserManagement::changePasswordClicked);
    connect(ui->b_change_role, &QPushButton::clicked, this, &UserManagement::changeRoleClicked);
    connect(ui->b_get_info, &QPushButton::clicked, this, &UserManagement::getUserInfoClicked);
    connect(ui->b_del_user_fav_star, &QPushButton::clicked, this, &UserManagement::deleteFavouriteClicked);

    //Set the QComboBox to display all roles
    ui->cb_rolelist->addItem(Accounts::Role::Admin);
    ui->cb_rolelist->addItem(Accounts::Role::User);
}

UserManagement::~UserManagement()
{
    delete ui;
}

void UserManagement::getUserInfoClicked() {
    //Get username, and role, show other additional info in tb_other_info box
    QString username = ui->le_usr_input->text();
    Account account = controller.getSessionManager()->getAccount(username);

    if(!account.isValid()) {
        ui->tb_other_info->setText(QString("%1 not found").arg(username));
        return;
    }

    //Username is correct, show role via the string we return
    ui->cb_rolelist->setCurrentIndex(ui->cb_rolelist->findText(account.getRole()));

    //Show ID, name and Distance of every favourited star as well
    QList<Star*> favorites = controller.getSessionManager()->favourites(account);

    QString info = QString("Info about %1 shown\n\n").arg(username);
    for(qsizetype i = 0; i < favorites.size(); i++) {
        QString name = favorites.at(i)->getName();
        QString id = QString::number(favorites.at(i)->getId());
        QString distance = QString::number(favorites.at(i)->getPosition()->getDistance());

        info.append(QString("Starname: %1 \n ID: %2 \n Distance: %3\n\n").arg(name, id, distance));
    }
    info.append(QString("Remove desired favourite by ID"));
    ui->tb_other_info->setText(info);
}

void UserManagement::deleteUserClicked() {
    //Get username from LineEdit, then find userID in database
    QString username = ui->le_usr_input->text();
    Account account = controller.getSessionManager()->getAccount(username);
    if(!account.isValid()) {
        ui->tb_other_info->setText(QString("%1 not found").arg(username));
        return;
    }

    //Remove all of their favourites
    QList<Star*> favorites = controller.getSessionManager()->favourites(account);
    QString extraInfo = QString();
    for(qsizetype i = 0; i < favorites.size(); i++) {
        if(!controller.getSessionManager()->removeFavourite(account, favorites.at(i))) {
            extraInfo.append(QString("StarID %1 failed to remove at account deletion\n").arg(favorites.at(i)->getId()));
        }
    }
    //Special treatment for AdminInit since if that is removed it'll be remade at startup
    if(username == Accounts::Admin::Username) {
        QString newPassword = "";
        for(int i = 0; i < 5; i++) {newPassword += cryptic::saltgenerator();}
        //In order to not repeat lines, use goto
        if(!controller.getSessionManager()->changePassword(account.getID(), newPassword)) goto fail;
        goto show_ui;
    }

    if(!controller.getSessionManager()->removeAccount(account.getID())) {
        fail:
        QString finalInformation = QString("%1 could not be removed\n\n").arg(username).append(extraInfo);
        ui->tb_other_info->setText(finalInformation);
        return;
    }
    show_ui:
    QString finalInformation = QString("%1 successfully removed").arg(username).append(extraInfo);
    ui->tb_other_info->setText(finalInformation);
}

void UserManagement::changePasswordClicked() {
    //Change the password using the one in the box
    QString password = ui->le_psw_input->text().trimmed();
    QString username = ui->le_usr_input->text();
    Account account = controller.getSessionManager()->getAccount(username);
    if(!account.isValid()) {
        ui->tb_other_info->setText(QString("%1 not found").arg(username));
        return;
    }
    //Change the password using id and password, do NOT allow empty passwords
    if(password.isEmpty() || !controller.getSessionManager()->changePassword(account.getID(), password)) {
        ui->tb_other_info->setText(QString("Could not change password"));
        return;
    }
    ui->tb_other_info->setText(QString("Password successfully changed"));
}

void UserManagement::changeRoleClicked() {
    //Get the username and make sure we can find the user
    QString username = ui->le_usr_input->text();
    Account account = controller.getSessionManager()->getAccount(username);
    if(!account.isValid()) {
        ui->tb_other_info->setText(QString("%1 not found").arg(username));
        return;
    }
    const QString role = ui->cb_rolelist->currentText();
    qDebug() << "Current role: " << role;
    if(!controller.getSessionManager()->changeRole(username, role)) {
        ui->tb_other_info->setText(QString("Could not change role"));
        return;
    }
    ui->tb_other_info->setText(QString("Role successfully changed"));
}

void UserManagement::deleteFavouriteClicked() {
    //Get the account of the user and choose star based on starID via the errorbox (gets from get info)
    Account account = controller.getSessionManager()->getAccount(ui->le_usr_input->text().trimmed());
    if(!account.isValid()) {
        ui->tb_other_info->setText(QString("Invalid username"));
        return;
    }
    //Two possible solutions, show Favourite as a search, which already has a function, or show via errorbox
    //Search -> has name, duplicates for a name not neccesary in the favourites, ID works all time
    if(ui->le_starID->text().trimmed().isEmpty()) {
        ui->tb_other_info->setText(QString("No starID used"));
        return;
    }
    //Remove
    auto star_by_id = controller.getStarManager()->getById();
    if(!controller.getSessionManager()->removeFavourite(account, star_by_id.value(ui->le_starID->text().trimmed().toULongLong()))) {
        ui->tb_other_info->setText(QString("Failed to remove favourite by ID"));
    } else {
        ui->tb_other_info->setText(QString("Favourite removed by ID from selected user"));
    }
}
