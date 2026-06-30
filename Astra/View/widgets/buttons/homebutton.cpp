#include "homebutton.h"

HomeButton::HomeButton(QWidget *parent, QSize size)
    :QToolButton(parent) {

    this->setIcon(QIcon(":/icons/home_icon.png"));
    this->setIconSize(size);
    this->resize(size);
    this->setToolButtonStyle(Qt::ToolButtonIconOnly);
    this->setStyleSheet(
        "QToolButton {"
        "background: transparent;"
        "border: none;"
        "}"
        );
    this->setToolTip("Home");
    this->raise();

}
