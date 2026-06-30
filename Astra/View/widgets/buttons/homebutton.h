#ifndef HOMEBUTTON_H
#define HOMEBUTTON_H

#include <QToolButton>

class HomeButton : public QToolButton
{
public:
    HomeButton(QWidget *parent = nullptr, QSize size = QSize(32,32));
};

#endif // HOMEBUTTON_H
