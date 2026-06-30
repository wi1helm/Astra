#include "body.h"

Body::Body(const QString name, Position *position, const double radius, const double mass)
    : name(name), position(position), renderPosition(nullptr), radius(radius), renderRadius(0), mass(mass) {
}

Body::~Body()
{
    delete position;
    delete renderPosition;
}

const QString Body::getName() const {
    return this->name;
}

double Body::getMass() const {
    return this->mass;
}

const Position* Body::getPosition() const {
    return this->position;
}

Position* Body::getRenderPosition() const {
    return this->renderPosition;
}

double Body::getRadius() const {
    return this->radius;
}

double Body::getRenderRadius() const {
    return this->renderRadius;
}

void Body::setRenderPosition(Position* position) {
    delete renderPosition;
    renderPosition = position;
}

void Body::setRenderRadius(double radius) {
    renderRadius = radius;
}
