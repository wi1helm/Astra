#ifndef HELPBUTTON_H
#define HELPBUTTON_H

#include <QWidget>
#include <QToolButton>

class HelpButton : public QToolButton
{
public:
    HelpButton(QWidget *parent = nullptr, QSize size = QSize(32,32));
};

#endif // HELPBUTTON_H
