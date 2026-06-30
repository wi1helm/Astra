#include <chrono>
#include <thread>

#include "userwidget.h"
#include "../admin/adminpanel.h"

UserWidget::UserWidget(IController& c, Galaxy& g, QWidget *parent)
    : QWidget(parent)
    , c(&c)
    , galaxyref(g)
{
    buildUI();
    applyStyle();

}

UserWidget::~UserWidget()
{
}

void UserWidget::buildUI()
{
    setMaximumHeight(300);


    setAttribute(Qt::WA_StyledBackground, true);


    //making widgets
    titleLabel = new QLabel("ACCOUNT", this);
    usernameInput = new QLineEdit(this);
    passwordInput = new QLineEdit(this);
    loginButton  = new QPushButton("Log in", this);
    signupButton = new QPushButton("Sign up", this);
    logoutButton = new QPushButton("Log out", this);
    adminButton = new QPushButton("⬡ Admin", this);
    favouritesButton= new QPushButton("★ Favourites", this);
    errorBox  = new QTextEdit(this);
    statusDot = new QLabel(this);
    statusDot->setObjectName("statusDot");



    //settings
    passwordInput->setEchoMode(QLineEdit::Password);
    usernameInput->setPlaceholderText("Username");
    passwordInput->setPlaceholderText("Password");
    errorBox->setReadOnly(true);
    errorBox->setFixedHeight(32);
    statusDot->setFixedSize(8,8);


    const int inputH = 36;
    const int btnH   = 32;
    usernameInput->setFixedHeight(inputH);
    passwordInput->setFixedHeight(inputH);
    loginButton->setFixedHeight(btnH );
    signupButton->setFixedHeight(btnH );
    logoutButton->setFixedHeight(24 );
    adminButton->setFixedHeight(btnH );
    favouritesButton->setFixedHeight(btnH );

    // Layout
    QVBoxLayout* vbox = new QVBoxLayout(this);
    vbox->setContentsMargins(10, 10, 10, 10);
    vbox->setSpacing(5);


    // Divider
    auto makeLine = [&]() {
        QFrame* l = new QFrame();
        l->setFrameShape(QFrame::HLine);
        l->setStyleSheet("border:none; border-top:1px solid #0f1528;");
        return l;
    };

    vbox->addWidget(makeLine());


    // Header
    QHBoxLayout* headerRow = new QHBoxLayout();
    headerRow->addWidget(titleLabel);
    headerRow->addStretch();
    headerRow->addWidget(statusDot);
    vbox->addLayout(headerRow);

    // Inputfält
    vbox->addWidget(usernameInput);
    vbox->addWidget(passwordInput);

    // Login/signup knappar
    QHBoxLayout* loginRow = new QHBoxLayout();
    loginRow->addWidget(signupButton);
    loginRow->addWidget(loginButton);
    loginRow->addWidget(logoutButton);
    vbox->addLayout(loginRow);



    vbox->addWidget(makeLine());


    // Admin/favourites knappar
    QHBoxLayout* actionRow = new QHBoxLayout();
    actionRow->addWidget(adminButton);
    actionRow->addWidget(favouritesButton);
    vbox->addLayout(actionRow);

    vbox->addWidget(makeLine());


    // Felruta
    vbox->addWidget(errorBox);

    vbox->addStretch();

    // Knappar döljs vid start
    logoutButton->hide();


    setLayout(vbox);

    // connect buttons
    connect(loginButton, &QPushButton::clicked, this, &UserWidget::on_b_login_clicked);
    connect(signupButton, &QPushButton::clicked, this, &UserWidget::on_b_singup_clicked);
    connect(logoutButton, &QPushButton::clicked, this, &UserWidget::on_b_logout_clicked);
    connect(adminButton, &QPushButton::clicked, this, &UserWidget::on_b_admin_clicked);
    connect(favouritesButton, &QPushButton::clicked, this, &UserWidget::on_b_favourites_clicked);
}

void UserWidget::applyStyle()
{

    setStyleSheet(R"(
        UserWidget{
            background-color: #0d0d0f;
            border: 1px solid #2a2a2e;
            border-radius: 10px;
        }
        QWidget {
            color: #e0e0e0;
            font-size: 12px;
        }
    )");

    titleLabel->setStyleSheet("color: #8b949e; font-size: 11px; font-weight: 600;");


    statusDot->setStyleSheet("background:#2a2a2e; border-radius:4px;");

    QString inputStyle = R"(
        QLineEdit {
            background-color: #0d1117;
            color: #e0e0e0;
            border: 1px solid #2a2a2e;
            border-radius: 6px;
            padding: 4px 8px;
        }
        QLineEdit:focus { border-color: #388bfd; }
    )";


    usernameInput->setStyleSheet(inputStyle);
    passwordInput->setStyleSheet(inputStyle);

    loginButton->setStyleSheet(R"(
        QPushButton {
            background-color: #388bfd;
            color: #0d1117;
            border: none;
            border-radius: 6px;
            font-weight: bold;
            padding: 2px 8px;
        }
        QPushButton:hover   { background-color: #58a6ff; }
        QPushButton:pressed { background-color: #1f6feb; }
    )");

    QString ghostBtn = R"(
        QPushButton {
            color: #8b949e;
            background-color: #111318;
            border: 1px solid #21262d;
            border-radius: 6px;
            padding: 2px 8px;
        }
        QPushButton:hover   { border-color: #8b949e; color: #e0e0e0; }
        QPushButton:pressed { background-color: #07090f; }
    )";

    signupButton->setStyleSheet(ghostBtn);
    adminButton->setStyleSheet(ghostBtn);
    favouritesButton->setStyleSheet(ghostBtn);

    logoutButton->setStyleSheet(R"(
        QPushButton {
            color: #f85149;
            background-color: #111318;
            border: 1px solid #21262d;
            border-radius: 6px;
            font-size: 11px;
            padding: 2px 6px;
        }
        QPushButton:hover   { background-color: #f85149; color: #0d1117; }
        QPushButton:pressed { background-color: #c0392b; }
    )");

    errorBox->setStyleSheet(R"(
        QTextEdit {
            background-color: #0d1117;
            color: #484f58;
            border: none;
            font-size: 11px;
        }
    )");

}



//Changes the error code if succedded to green otherwise to red
void UserWidget::setMessage(const QString& msg, bool succ)
{
    errorBox->setStyleSheet(QString(R"(
        QTextEdit {
            background-color: #0d1117;
            color: %1;
            border: none;
            font-size: 11px;
        }

    )").arg(succ ? "#238636" : "#f85149"));
    errorBox->setText(msg);
}


void UserWidget::on_b_singup_clicked() {
    //Delay in milliseconds
    int delay = 3000;
    //get username and password
    QString username = usernameInput->text();
    QString password = passwordInput->text();
    //try to sign up via controller->database

    if(username.isEmpty() || password.isEmpty()) {
        setMessage("Please enter username and password");
        return;
    }

    if(!c->getSessionManager()->signup(username, password)) {
        //display another user with that username exists
        setMessage("Someone with this username already exists, please choose another");
        return;
    }

    //Hide adminpanel at signup
    adminButton->hide();

    //sign up was successful, display success and log user in with "delay" second delay
    setMessage(QString("You have been registeras as %1 and will be logged in in %2 seconds").arg(username).arg(delay/1000).toStdString().c_str(), true);

    //use login function with delay
    QTimer::singleShot(delay, this, [this]() {
        this->on_b_login_clicked();
    });
    //if(!c->dbLogin(username, password))
    //    ui->te_errorbox->setText("Something went wrong, try loggin in again");
}

void UserWidget::on_b_login_clicked() {
    //get username and password
    QString username = usernameInput->text();
    QString password = passwordInput->text();
    qDebug() << "Username: " << username << " password: " << password;



    //check if the usr or psw textbox is not empty
    if(username.isEmpty() || password.isEmpty())
    {
        setMessage("Please enter a username and password");
        return;
    }

    //try logging in
    if(!c->getSessionManager()->login(username, password)) {
        setMessage("Incorrect username or password");
        return;
    }


    statusDot->setStyleSheet("background:#238636; border-radius:4px;");


    //Expected state is a logouted user, aka Guest
    //Make login and sign up invisible, make logout visible, make adminpanel visible if they are admin
    setMessage("You have been logged in", true);

    emit loggedIn();

    if(c->getSessionManager()->getCurrentAccount()->getRole() == Accounts::Role::Admin) {
        adminButton->show();
    }

    //Show username but remove password boxes, also lock username until logout
    signupButton->hide();
    loginButton->hide();
    passwordInput->hide();

    usernameInput->setReadOnly(true);
    logoutButton->show();
    return;
}

void UserWidget::on_b_logout_clicked() {
    //Change the user by logging out user from controller and userLogout will sign in Guest again
    c->getSessionManager()->logout();
    if(c->getSessionManager()->getCurrentAccount() != nullptr) {
        setMessage("Logout failed");
        return;
    }

    usernameInput->clear();
    passwordInput->clear();
    statusDot->setStyleSheet("background:#2a2a2e; border-radius:4px;");

    //change button visibility
    adminButton->hide();
    logoutButton->hide();

    loginButton->show();
    signupButton->show();

    passwordInput->show();
    usernameInput->setReadOnly(false);

    emit loggedOut();

    //Set te_errorbox text for UI tests
    setMessage("Logout done", true);
}

void UserWidget::on_b_admin_clicked() {
    //Edge case where admin button shows as logged out state
    if(!c->getSessionManager()->getCurrentAccount())
        goto no_admin;
    //Verify the user is an admin as a safety check
    if(c->getSessionManager()->getCurrentAccount()->getRole() != Accounts::Role::Admin) {
        no_admin:
        //User is not admin but managed to press adminbutton
        setMessage("You do not have admin privileges");
        return;
    }
    //open up a new Adminpanel
    AdminPanel* adminpanel = new AdminPanel(*c,galaxyref);
    //As a new window set a title, a size and delete it when closed to avoid memory leaks
    adminpanel->setWindowTitle("Admin View");
    adminpanel->resize(400, 400);
    adminpanel->setAttribute(Qt::WA_DeleteOnClose);
    //Show panel
    adminpanel->show();
    //Update te_errorbox for ui tests
    setMessage("Adminpanel Opened");
}

void UserWidget::on_b_favourites_clicked() {
    //Make sure user is not guest

    Account* account = c->getSessionManager()->getCurrentAccount();

    if(!account) {
        setMessage("You are not logged in");
        return;
    }
    //Get favourites from database
    QList<Star*> favourites = c->getSessionManager()->favourites(*account);
    //See if the user has any favourites
    if(favourites.constBegin() == favourites.constEnd()) {
        setMessage("You have no Stars favourited");
        return;
    }
    //User has favourites, open new result window with them
    Results* temp = new Results(12, favourites, galaxyref);
    temp->setAttribute(Qt::WA_DeleteOnClose);
    temp->setWindowTitle("Favourites");
    temp->resize(700, 500);
    temp->loadPage();
    temp->show();
    qDebug() << "Displaying favourites";
    setMessage("Favourites shown");
}
