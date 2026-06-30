#include "cartesianposition.h"

CartesianPosition::CartesianPosition(double x, double y, double z)
    : Position(), position(QVector3D(x,y,z)) {}

CartesianPosition::CartesianPosition(QVector3D vector)
    : Position(), position(vector) {}

QVector3D CartesianPosition::toVector() const {
    return this->position;
}

double CartesianPosition::getDistance() const {
    return this->position.distanceToPoint(QVector3D(0,0,0));
}

void CartesianPosition::setVector(const QVector3D& vector)
{
    position = vector;
}
