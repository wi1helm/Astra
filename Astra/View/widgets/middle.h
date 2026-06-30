#ifndef MIDDLE_H
#define MIDDLE_H

#include <QWidget>
#include <QLayout>

#include "controller.h"
#include "search/searchbar.h"
#include "buttons/filterbutton.h"
#include "buttons/helpbutton.h"
#include "buttons/userbutton.h"
#include "buttons/homebutton.h"
#include "widgets/buttons/perspectivebutton.h"
#include "buttons/perspectivebutton.h"
#include "zoom/zoom.h"


class Middle : public QWidget
{
    Q_OBJECT
public:
    explicit Middle(Controller &controller, Galaxy& galaxy, QWidget *parent = nullptr);

private:

    void createSearch();
    void createButtons();

    QVBoxLayout* layout;
    QHBoxLayout* searchLayout;
    QHBoxLayout* buttonsLayout;

    // Widgets för knapp rutan
    UserButton* userButton;
    HomeButton* homeButton;
    HelpButton* helpButton;
    Controller& controller;
    Galaxy& galaxy;
    PerspectiveButton *perspectiveButton;

    // Widgets för sökrutan
    SearchBar* searchBar;
    FilterButton* filterButton;
    FilterWidget filterwidget;



signals:
    void userButtonClicked();
    void helpButtonClicked();
    void homeButtonClicked();
    void perspectiveButtonClicked();
    void filterButtonClicked(QPoint pos);
};

#endif // MIDDLE_H
