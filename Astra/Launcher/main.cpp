#include "view.h"
#include "controller.h"

#include <QApplication>
#include <QLoggingCategory>
#include "controller.h"

#include "data/database/sqlitedatabase.h"
#include "data/dataset/defaultdatagenerator.h"

#include "session/sessionmanager.h"
#include "data/starmanager.h"

#include <QApplication>
#include <QDebug>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    // Database
    IDataBase* database = new SQLiteDataBase();
    // Generator
    IDataGenerator* generator = new DefaultDataGenerator();

    // Managers
    StarManager* starManager = new StarManager(database, generator);
    SessionManager* sessionManager = new SessionManager(database, starManager);

    // Backend
    Controller controller(starManager, sessionManager);

    // Frontend
    View view(controller);

    view.show();

    starManager->init();
    sessionManager->init();

    int result = a.exec();

    // Cleanup delete in reverse order of creation
    delete starManager;
    delete sessionManager;
    delete generator;
    delete database;

    return result;
}

