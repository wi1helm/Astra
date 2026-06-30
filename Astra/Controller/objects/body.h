#ifndef OBJECTS_H
#define OBJECTS_H

#include <QtCore>
#include "../position/position.h"

class Body
{
public:
    Body(const QString name, Position *position = nullptr , const double radius = 0, const double mass = 0);
    virtual ~Body();

    virtual void computeRender() = 0;

    const QString getName() const;
    void setName(const QString& name) {this->name = name;}
    double getMass() const;
    void setMass(double mass) {this->mass = mass;}

    const Position* getPosition() const;
    /**
     * @brief setPosition sets a new position and deletes the previous one
     * @param pos is the new position
     * @author Andreas Claesson
     */
    void setPosition(Position* pos) {delete position; position = pos;}
    Position* getRenderPosition() const;

    double getRadius() const;
    void setRadius(double radius) {this->radius = radius;}
    double getRenderRadius() const;

    void setRenderPosition(Position* position);
    void setRenderRadius(double radius);

protected:
    QString name;

    Position *position;
    Position *renderPosition;

    double radius;
    double renderRadius;

    double mass;
};

#endif
