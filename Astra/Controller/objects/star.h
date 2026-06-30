#ifndef STAR_H
#define STAR_H

#include "body.h"
#include <QColor>

class Star : public Body
{
public:
    Star(const QString name, const double radius = 0, const QColor color = QColor("white"), Position* position = nullptr, const QString spectralClass = QString(), const double luminosity = 0, const double mass = 0, const int id = -1);

    QString getSpectralClass() const;
    void setSpectralClass(const QString& spectralclass) {this->spectralClass = spectralclass;}

    double getLuminosity() const;
    void setLuminosity(double luminosity) {this->luminosity = luminosity;}
    double getRenderLuminosity() const;

    QColor getColor() const;
    void setColor(QColor colour) {color = colour;}

    int getId() const;

    void computeRender() override;

    double getSolarRadius() const;
    double getSolarLuminocity() const;
    double getSolarMass() const;
    double getDistance() const;

private:
    QColor color;
    QString spectralClass;
    double luminosity;
    const int id;
};

#endif
