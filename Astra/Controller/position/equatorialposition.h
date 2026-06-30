#ifndef EQUATORIALPOSITION_H
#define EQUATORIALPOSITION_H

#include "position.h"

class EquatorialPosition : public Position
{
public:
    EquatorialPosition(double ra, double dec, double distance);
    QVector3D toVector() const override;
    double getDistance() const override;
    void setVector(const QVector3D& v) override;
    double getRa()  const;
    double getDec() const;
private:
    double ra;
    double dec;
    double distance;

};

#endif // EQUATORIALPOSITION_H
