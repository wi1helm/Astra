#ifndef CONTROLLER_H
#define CONTROLLER_H

#include "session/sessionmanager.h"
#include "data/starmanager.h"

class IController {
public:
    IController() {}
    virtual StarManager* getStarManager() = 0;
    virtual SessionManager* getSessionManager() = 0;
public slots:
    virtual void onStarDelete(const int starID)=0;

};


class Controller : public IController
{
public:
    Controller(StarManager* starManager, SessionManager* sessionManager);

    StarManager* getStarManager() override;
    SessionManager* getSessionManager() override;

public slots:
    void onStarDelete(const int starID) override;

private:
    StarManager* starManager;
    SessionManager* sessionManager;
};

#endif // CONTROLLER_H
