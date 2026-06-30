#include <QCoreApplication>
#include <QApplication>
#include <QTest>
#include <QObject>

// add necessary includes here
#include "widgets/user/userwidget.h"
#include "controller.h"
#include "../View/ui_userwidget.h"

class MockController : public ControllerInterface {
public:
    MockController() : ControllerInterface(), user(new Account("Test", "Guest")) {}
    //Static cast function to deep copy
    MockController(ControllerInterface*& c) {this->user = &c->getUser();}
    ~MockController() {delete user;}
    bool dbSignUp(QString username, QString password) override {if(username == "false"){return false;} return true;}
    bool dbLogin(QString username, QString password) override {if(username == "false"){return false;} return true;}
    void userLogout() override {return;}
    Account& getUser() override {return *user;}
    void setUser(QString usr_name, QString role) {delete user; user = new Account(usr_name, role);}
    std::vector<QString> getUserData(const QString &username) {return std::vector<QString>{"hello"};}
    bool removeAccount(unsigned long long int id) {if(id == 0) {return false;} return true;}
    bool changeAccountPassword(unsigned long long id, const QString &password) {if(id == 0) {return false;} return true;}
    bool changeRole(const QString &username, const QString &rolename) {if(username == "true") {return true;} return false;}
    QList<Star*> getUserFavourite(const QString &username) {return QList<Star*>{};}
    QList<Star*> getUserFavourite() {return QList<Star*>{};}
private:
    Account* user;
};

//Convertion function for mock controller to set user
//Dynamic cast if needed to tell compiler it is a mock controller
inline void setMockUser(ControllerInterface* controller, QString usr_name, QString role) {
    MockController* mock = dynamic_cast<MockController*>(controller);
    if(mock)
        mock->setUser(usr_name, role);
}

class TestWidgetUI : public QObject
{
    Q_OBJECT

public:
    TestWidgetUI();
    ~TestWidgetUI();

private slots:
    void initTestCase();
    void init();
    void cleanupTestCase();
    void cleanup();
    //Simulates sign in with a username that isn't taken
    void test_userwidget_signupButtonPass();
    //Simulated sign in with a username that's already taken
    void test_userwidget_signupButtonFail();
    //Attemps to login to a user that is not in the database
    void test_userwidget_loginButton_userNotExist();
    //Simulates loggin into a user in the database
    void test_userwidget_loginButton_userExist();
    //Simulates logging out from being a user
    void test_userwidget_logoutButton();
    //Simulates opening the adminpanel as an Admin
    void test_userwidget_adminpanelButtonAdmin();
    //Simulates opening the adminpanel as a regular user
    void test_userwidget_adminpanelButtonUser();
private:
    UserWidget* userwidget;
    ControllerInterface* mockC;

};

TestWidgetUI::TestWidgetUI() {
}

TestWidgetUI::~TestWidgetUI() {
    delete userwidget;
    delete mockC;
}

void TestWidgetUI::initTestCase()
{
    mockC = new MockController;
    userwidget = new UserWidget(*mockC);
    QVERIFY2(mockC != nullptr && userwidget != nullptr, "Failed to initiate mockcontroller or widget");
}

void TestWidgetUI::init()
{
    // code to be executed before each test function
}

void TestWidgetUI::cleanupTestCase()
{
    // code to be executed after the last test function
}

void TestWidgetUI::cleanup()
{
    // code to be executed after each test function
    //Remove text from all boxes
    userwidget->ui->te_errorbox->setText("");
    userwidget->ui->te_psw_input->setText("");
    userwidget->ui->te_usr_input->setText("");
    //Reset user priviliges
    setMockUser(mockC, "Test", "Guest");
}

void TestWidgetUI::test_userwidget_adminpanelButtonAdmin() {
    //Try pressing the adminpanelbutton
    setMockUser(mockC, "TestAdmin", "Admin");
    qDebug() << "Role: " << userwidget->c->getUser().getRole();
    QTest::mouseClick(userwidget->ui->b_admin, Qt::LeftButton);
    QString result = userwidget->ui->te_errorbox->toPlainText();
    QString expected = "Adminpanel Opened";
    QVERIFY2(result == expected, "Adminpanel was not opened for admin");
}

void TestWidgetUI::test_userwidget_adminpanelButtonUser() {
    //Try pressing the adminpanelbutton
    setMockUser(mockC, "Testuser", "User");
    qDebug() << "Role: " << userwidget->c->getUser().getRole();
    QTest::mouseClick(userwidget->ui->b_admin, Qt::LeftButton);
    QString result = userwidget->ui->te_errorbox->toPlainText();
    QString expected = "You do not have admin privileges";
    QVERIFY2(result == expected, "Adminpanel was opened for user without admin");
}

void TestWidgetUI::test_userwidget_loginButton_userExist() {    
    QTest::keyClicks(userwidget->ui->te_usr_input, "Login");
    QTest::keyClicks(userwidget->ui->te_psw_input, "pass");
    QTest::mouseClick(userwidget->ui->b_login, Qt::LeftButton);
    QString result = userwidget->ui->te_errorbox->toPlainText();
    QString expected = "You have been logged in";
    qDebug() << "result: " << result << "\nExpected: " << expected;
    QVERIFY2(result == expected, "Login failed");
}

void TestWidgetUI::test_userwidget_loginButton_userNotExist() {
    QTest::keyClicks(userwidget->ui->te_usr_input, "false");
    QTest::keyClicks(userwidget->ui->te_psw_input, "fail");
    QTest::mouseClick(userwidget->ui->b_login, Qt::LeftButton);
    QString result = userwidget->ui->te_errorbox->toPlainText();
    QString expected = "Incorrect username or password";
    //qDebug() << "result: " << result.toStdString().c_str() << "\nExpected: " << expected.toStdString().c_str();
    QVERIFY2(result == expected, "Login did not fail as expected");
}

void TestWidgetUI::test_userwidget_logoutButton() {
    //Click logout button and see if the te_errorbox is set correctly
    QTest::mouseClick(userwidget->ui->b_logout, Qt::LeftButton);
    QString result = userwidget->ui->te_errorbox->toPlainText();
    QString expected = "Logout done";
    QVERIFY2(result == expected, "Logout did not work");
}

void TestWidgetUI::test_userwidget_signupButtonPass() {
    //Set username password and press sign up
    QTest::keyClicks(userwidget->ui->te_usr_input, "true");
    QTest::keyClicks(userwidget->ui->te_psw_input, "pass");
    QTest::mouseClick(userwidget->ui->b_singup, Qt::LeftButton);
    //Get result and validate it
    QString result = userwidget->ui->te_errorbox->toPlainText();
    QString expected = "You have been registeras as true and will be logged in in 3 seconds";
    QVERIFY2(result == expected, "Signup was not executed correctly");
}

void TestWidgetUI::test_userwidget_signupButtonFail() {
    //Set username password and press sign up
    QTest::keyClicks(userwidget->ui->te_usr_input, "false");
    QTest::keyClicks(userwidget->ui->te_psw_input, "pass");
    QTest::mouseClick(userwidget->ui->b_singup, Qt::LeftButton);
    //Get result and validate it
    QString result = userwidget->ui->te_errorbox->toPlainText();
    QString expected = "Someone with this username already exists, please choose another";
    QVERIFY2(result == expected, "Signup was not executed correctly");
}

QTEST_MAIN(TestWidgetUI)

#include "tst_testwidgetui.moc"
