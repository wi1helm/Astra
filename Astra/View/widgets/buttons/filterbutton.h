#ifndef FILTERBUTTON_H
#define FILTERBUTTON_H

#include <QToolButton>
#include <QWidget>

class FilterButton : public QToolButton
{
public:
    explicit FilterButton(QWidget *parent = nullptr, QSize size = QSize(32,32));
};

#endif // FILTERBUTTON_H
