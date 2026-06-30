#include "filterbutton.h"

FilterButton::FilterButton(QWidget *parent, QSize size)
    :QToolButton(parent)
{
    this->setIcon(QIcon(":/icons/filter_icon.png"));
    this->setIconSize(size);
    this->resize(size);
    this->setToolButtonStyle(Qt::ToolButtonIconOnly);
    this->setStyleSheet(
        "QToolButton {"
        "background: transparent;"
        "border: none;"
        "}"
        );
    this->setToolTip("Filter");
    this->raise();
}
