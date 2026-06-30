#include "controller.h"

Controller::Controller(StarManager* starManager, SessionManager* sessionManager)
    : IController(), starManager(starManager), sessionManager(sessionManager) {}

StarManager* Controller::getStarManager()
{
    return starManager;
}

SessionManager* Controller::getSessionManager()
{
    return sessionManager;
}

void Controller::onStarDelete(const int starID){
    //Make the query to remove all stars from the favorite list
    QString query = QString("DELETE FROM Favourite WHERE s_id LIKE '%1'").arg(starID);
    getSessionManager()->getDatabase()->execute(query);

}
