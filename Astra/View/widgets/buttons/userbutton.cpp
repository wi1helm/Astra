#include "userbutton.h"

UserButton::UserButton(QWidget *parent, QSize size)
    :QToolButton(parent)
{
    this->setIcon(QIcon(":/icons/user_icon.png"));
    this->setIconSize(size);
    this->resize(size);
    this->setToolButtonStyle(Qt::ToolButtonIconOnly);
    this->setStyleSheet(
        "QToolButton {"
        "background: transparent;"
        "border: none;"
        "}"
        );
    this->setToolTip("Account");
    this->raise();

}
