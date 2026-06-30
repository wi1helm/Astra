#include "favoritebutton.h"

#include "session/account.h"
#include "session/sessionmanager.h"

#include <QDebug>

FavoriteButton::FavoriteButton(
    Controller& controller,
    QWidget *parent,
    QSize size
    )
    : QToolButton(parent),
    controller(controller)
{
    setIcon(QIcon(":/icons/favorite.svg"));
    setIconSize(size);
    resize(size);

    setToolButtonStyle(Qt::ToolButtonIconOnly);

    setStyleSheet(
        "QToolButton {"
        "background: transparent;"
        "border: none;"
        "}"
        );

    setToolTip("Favorite Star");

    connect(this, &QToolButton::clicked,
            this, &FavoriteButton::handleClick);
}

void FavoriteButton::setStar(Star* star)
{
    currentStar = star;
    updateState();
}

bool FavoriteButton::isFavorited(Account* account)
{
    if (!account || !currentStar)
        return false;

    QList<Star*> stars =
        controller.getSessionManager()->favourites(*account);

    for (Star* star : stars) {

        if (star->getId() == currentStar->getId()) return true;
    }

    return false;
}

void FavoriteButton::updateState()
{
    Account* account =
        controller.getSessionManager()->getCurrentAccount();

    if (!account || !currentStar) {
        setIcon(QIcon(":/icons/favorite.svg"));
        return;
    }

    if (isFavorited(account)) {
        setIcon(QIcon(":/icons/favorited.svg"));
    }
    else {
        setIcon(QIcon(":/icons/favorite.svg"));
    }
}

void FavoriteButton::handleClick()
{
    if (!currentStar)
        return;

    Account* account =
        controller.getSessionManager()->getCurrentAccount();

    if (!account) {

        QMessageBox::information(
            this,
            "Login Required",
            "You need to be logged in to favorite stars."
            );

        return;
    }

    if (isFavorited(account)) {

        controller.getSessionManager()->removeFavourite(*account, currentStar);

        setIcon(QIcon(":/icons/favorite.svg"));
    }
    else {

        controller.getSessionManager()->addFavourite(*account, currentStar);

        setIcon(QIcon(":/icons/favorited.svg"));
    }
}
