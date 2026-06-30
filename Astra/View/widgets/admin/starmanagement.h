#ifndef STARMANAGEMENT_H
#define STARMANAGEMENT_H

#include <QWidget>
#include "controller.h"

namespace Ui {
class StarManagement;
}

class StarManagement : public QWidget
{
    Q_OBJECT

public:
    explicit StarManagement(IController& controller, bool deleteOnClose = true, QWidget *parent = nullptr);
    ~StarManagement();

private:
    Ui::StarManagement *ui;
    IController& controller;
private slots:
    /**
     * @brief onRemoveStarClicked Removes a star by the name in the name field of the ui
     */
    void onRemoveStarClicked();
    /**
     * @brief onAddStarClicked Adds a star based on the fields in the ui
     */
    void onAddStarClicked();
    /**
     * @brief onChangeStarClicked Changes a stars information based on the name in the ui
     */
    void onChangeStarClicked();
signals:
    void renderChange(const QList<Star*>& stars);
    void deleteFavorites(const int starID);
};

#endif
