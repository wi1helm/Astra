#ifndef FILTERWIDGET_H
#define FILTERWIDGET_H

#include <QWidget>
#include <QComboBox>
#include "controller.h"
#include "objects/star.h"
#include <QPaintEvent>



namespace Ui {
class FilterWidget;
}

/**
 * @brief The FilterWidget class is a widget class for handling filters
 * @details Getters are used to retribe the details of the filters the widget handles
 * The bool filtered tells wether or not the things have changed, except spectral class since that will be changed from skip to it's actual thing
 * @author Felicia Johansson & Andreas Claesson
 */
class FilterWidget : public QWidget
{
    Q_OBJECT

public:
    explicit FilterWidget(Controller& controlref, QWidget *parent = nullptr);
    ~FilterWidget();
    /**
     * @brief All get methods are used to retrive either an edited value from a box, or a default value
     * @return Returns a string of an edited value or a default value
     * @author Andreas Claesson
     */
    QString getDiameterMin() const;
    QString getDiameterMax() const;
    QString getMassMin() const;
    QString getMassMax() const;
    QString getDistMin() const;
    QString getDistMax() const;
    QString getLuminosityMin() const;
    QString getLuminosityMax() const;
    QString getRaMin() const;
    QString getRaMax() const;
    QString getDecMin() const;
    QString getDecMax() const;
    QString getSpectralClass() const;
    /**
     * @brief is<name>filtered are bool methods for other funtions to know what has been edited and to be used, this avoids using all filters at the same time when not neccessary
     * @details If the bool is true but the box is empty, another check within the getters will ensure that an empty box returns a default value
     * @return Returns the bool of wether or not something has been filtered
     */
    bool isDiameterFiltered() const {return isdiameterfiltered;}
    bool isMassFiltered() const {return ismassfiltered;}
    bool isDistFiltered() const {return isdistancefiltered;}
    bool isSpectralClassFiltered() const {return isspectralclassfiltered;}
    bool isRaFiltered() const {return israfiltered;}
    bool isDecFiltered() const {return isdecfiltered;}
    bool isLuminosityFiltered() const {return isluminosicytfiltered;}
    void applyStyle();
private:
    Ui::FilterWidget *ui;
    Controller& controller;
    //Private members for tracking spectralclass, as that is a special case
    QString spectralclass;

    /**
     * @brief Filteres high and low desciption
     * @details bools for keeping track of when a field has been edited
     * @author Andreas Claesson
     */
    bool isdiameterfiltered;
    bool ismassfiltered;
    bool isdistancefiltered;
    bool israfiltered;
    bool isdecfiltered;
    bool isluminosicytfiltered;
    bool isspectralclassfiltered;


    void paintEvent(QPaintEvent *event) override;


public slots:
    /**
     * @brief on_b_apply_filters_clicked Applies the filters and makes a filtered search on the stars to render
     */
    void on_b_apply_filters_clicked();
    void toggle(QPoint pos);
    void spectralClassFilter();

signals:
    /**
     * @brief FilterToRender A signal sent to a galaxy class for rendering stars
     * @param to_render is a Vector of star pointers that need rendering
     */
    void FilterToRender(const QList<Star*>& to_render);
};



#endif // FILTERWIDGET_H
