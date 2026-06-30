#include "perspectivebutton.h"

PerspectiveButton::PerspectiveButton(QWidget *parent, QSize size)
    :QToolButton(parent)
{
    this->setIcon(QIcon(":/icons/telescope_icon.png"));
    this->setIconSize(size);
    this->resize(size);
    this->setToolButtonStyle(Qt::ToolButtonIconOnly);
    this->setStyleSheet(
        "QToolButton {"
        "background: transparent;"
        "border: none;"
        "}"
        );
    this->setToolTip("perspective");
    this->raise();
}
