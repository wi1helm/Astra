#ifndef CARTESIANPOSITION_H
#define CARTESIANPOSITION_H

#include "position.h"

class CartesianPosition : public Position
{
public:
    CartesianPosition(double x, double y, double z);
    CartesianPosition(QVector3D vector);
    QVector3D toVector() const override;
    double getDistance() const override;

    void setVector(const QVector3D& vector) override;
private:
    QVector3D position;
};


#endif // CARTESIANPOSITION_H
