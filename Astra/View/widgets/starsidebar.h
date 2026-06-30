#ifndef STARSIDEBAR_H
#define STARSIDEBAR_H

#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QToolButton>
#include "controller.h"
#include <QtCharts/QAreaSeries>
#include <QtCharts/QLineSeries>
#include <QtCharts/QChart>
#include <QtCharts/QChartView>
#include "buttons/favoritebutton.h"
class StarSidebar : public QWidget
{
    Q_OBJECT
public:
    explicit StarSidebar(Controller& controller, QWidget *parent = nullptr);
    FavoriteButton* getFavoriteButton();

public slots:
    void openInfo();
    void spectralChart();

private:
    QVBoxLayout* outerLayout;
    QVBoxLayout* layout;
    QWidget* container;

    QLabel* nameLabel;
    FavoriteButton* favButton;
    QLabel* spectralClassLabel;
    QLabel* massLabel;
    QLabel* colorLabel;
    QLabel* diameterLabel;
    QLabel* distanceFromSun;
    QLabel* luminosityLabel;
    QLabel* positionLabel;

    QChartView* chartView;
    Controller& controller;

signals:
};

#endif // STARSIDEBAR_H
