#ifndef LOADING_H
#define LOADING_H

#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>

class Loading : public QWidget
{
    Q_OBJECT
public:
    explicit Loading(QWidget *parent = nullptr);

private:
    QLabel *messageLabel;
public slots:
    void showText(const QString &text);
    void hideText();

};

#endif // LOADING_H
