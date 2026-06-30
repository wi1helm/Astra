#ifndef POSITION_H
#define POSITION_H


#include <QVector3D>
#include <QString>
class CartesianPosition;
class EquatorialPosition;

class Position {
public:
    virtual ~Position() = default;
    virtual QVector3D toVector() const = 0;
    virtual double getDistance() const = 0;
    virtual void setVector(const QVector3D& v) = 0;
};

#endif // POSITION_H
