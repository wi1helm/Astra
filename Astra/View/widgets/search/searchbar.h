#ifndef SEARCHBAR_H
#define SEARCHBAR_H

#include <QWidget>
#include "controller.h"
#include "widgets/search/results.h"
#include "widgets/filter/filterwidget.h"
#include "galaxy.h"

namespace Ui {
class SearchBar;
}

class SearchBar : public QWidget
{
    Q_OBJECT

public:
    explicit SearchBar(Controller& controller, FilterWidget& filters, Galaxy& g, QWidget *parent = nullptr);
    ~SearchBar();

private:
    Ui::SearchBar *ui;
    Controller& c;
    FilterWidget& filters;
    Galaxy& g;
private slots:
    /**
     * @brief search Performs a search for stars matching any filters applied and that matches any string within a name of a star
     */
    void search();
};

#endif // SEARCHBAR_H
