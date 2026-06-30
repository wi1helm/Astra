#include "equatorialposition.h"
#include <QtMath>

EquatorialPosition::EquatorialPosition(double ra, double dec, double distance)
    : ra(ra), dec(dec), distance(distance) {}

QVector3D EquatorialPosition::toVector() const {
    // 1. Convert degrees to radians
    double radRa = qDegreesToRadians(ra);
    double radDec = qDegreesToRadians(dec);

    // 2. Spherical to Cartesian math
    float x = distance * cos(radDec) * cos(radRa);
    float y = distance * cos(radDec) * sin(radRa);
    float z = distance * sin(radDec);

    return QVector3D(x, y, z);
}

double EquatorialPosition::getDistance() const {
    return distance;
}

void EquatorialPosition::setVector(const QVector3D& v)
{
    Q_UNUSED(v);
    qWarning("EquatorialPosition::setVector should not be used");
}

double EquatorialPosition::getRa()  const { return ra; }
double EquatorialPosition::getDec() const { return dec; }
