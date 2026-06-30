#ifndef GALAXY_H
#define GALAXY_H

#include <QQuickWidget>
#include <QQmlContext>
#include <QQmlEngine>
#include "objects/star.h"
#include "star/starinstancer.h"
#include "controller.h"
class Galaxy : public QQuickWidget
{
    Q_OBJECT //hehe
public:
    explicit Galaxy(Controller &controller, QWidget *parent = nullptr);
    // These are qml callable from qml. used when a click or double click is triggerd.
    Q_INVOKABLE void onStarClicked(int index);
    Q_INVOKABLE void onStarDoubleClicked(int index);
    Q_INVOKABLE void updateZoom(int delta);

    // Selects a star, this action means to openInfo, same action as clicking a star
    void selectStar(const Star* star);
    // Navigates to a star and stars orbit it but does not select it. basiclly movoes to the star. same action as double clicking.
    void orbitStar(const Star* star);
    void orbitPoint(const QVector3D position, double radius = Stars::Orbit::STANDARD_ORBIT_FROM_STAR);
    void setZoom(double radius, const bool perspectiveButtonCall = false);
    void setCamera(const QVector3D origin, const double radius, const double yaw, const double pitch);

private:
    StarInstancer instancer;
    Controller &controller;

    /**
    * @brief A cache to hold render index -> star object. WHen rendering stars each star is added into a buffer, indexes in this buffes is the index stars are given when clicked
    * When filtering this buffer will not be the same as database id, thats why this exists
    *
    * @author Wilhelm Lidblad Jerrestål
    */
    QVector<Star*>    renderList;
    /**
    * @brief A cache to star object -> render index. When searthing or doing front end actions that need to move to or get the renderd objects index from a star object
    * this reverse hashmap is needed. (example: galaxy.moveTo(reverseRenderList(star)); )
    *
    * @author Wilhelm Lidblad Jerrestål
    */
    QHash<Star*, int> inverseRenderList;

    double currentMinZoom() const;

signals:
    void openInfo();
    void zoomUpdateSlider(int zoomValue);
    void doneRendering();
    void setLoadingText(QString msg);
public slots:
    void render(const QList<Star*> &stars);

};

#endif // GALAXY_H
