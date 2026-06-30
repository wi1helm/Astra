#ifndef RESULTS_H
#define RESULTS_H

#include <QWidget>
#include "objects/body.h"
#include "objects/star.h"
#include "galaxy.h"

namespace Ui {
class Results;
}

class Results : public QWidget
{
    Q_OBJECT

public:
    /**
     * @brief Results is a QTableWidget QWidget owner that will display Star objects
     * @param rows The amount of stars per page shown
     * @param columns The amount of data from the star objects to be shown
     * @param data The objects that will be shown
     * @param parent Parent window
     * @author Andreas Claesson
     */
    explicit Results(int rows, const QList<Star*> data, Galaxy& g, QWidget *parent = nullptr);
    ~Results();
    /**
     * @brief loadPage Loads a page of data
     * @author Andreas Claesson
     */
    void loadPage();
private:
    Ui::Results *ui;
    /**
     * @brief page is used when displaying more than rows count at creation
     * @author Andreas Claesson
     */
    int page;
    int max_page;
    QList<Star*> data;
    Galaxy& g;
    char rowcount;
private slots:
    /**
     * @brief on_b_next_clicked goes forward a page in the results widget
     * @author Andreas Claesson
     */
    void on_b_next_clicked();
    /**
     * @brief on_b_prev_clicked goes back a page in the results widget
     * @author Andreas Claesson
     */
    void on_b_prev_clicked();
    /**
     * @brief onCellClicked Goes to the star that is in that row
     * @author Andreas Claesson
     */
    void onCellClicked(int row, int column);
};

#endif // RESULTS_H
