#ifndef USERBUTTON_H
#define USERBUTTON_H

#include <QToolButton>
#include <QWidget>

class UserButton : public QToolButton
{
public:
    explicit UserButton(QWidget *parent = nullptr, QSize size = QSize(32,32));


};

#endif // USERBUTTON_H
