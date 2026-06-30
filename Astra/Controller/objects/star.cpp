#include "star.h"
#include <cmath>
#include "constants.h"
#include "position/cartesianposition.h"
Star::Star(const QString name, const double radius, const QColor color, Position* position, const QString spectralClass, const double luminosity, const double mass, const int id)
    : Body(name, position, radius, mass), color(color), spectralClass(spectralClass), luminosity(luminosity), id(id) {}

QString Star::getSpectralClass() const {
    return spectralClass;
}

double Star::getLuminosity() const {
    return luminosity;
}

double Star::getRenderLuminosity() const {
    return getSolarLuminocity();
}

QColor Star::getColor() const {
    return color;
}

int Star::getId() const {
    return id;
}

void Star::computeRender() {
    if (this->getPosition() == nullptr) {
        renderPosition = nullptr;
        renderRadius = 0;
        return;
    }

    QVector3D vector = this->getPosition()->toVector();
    renderPosition = new CartesianPosition(vector * Universe::GALAXY_UNITS_PER_LIGHTYEAR);

    double r = getSolarRadius();
    double t = std::cbrt(r); // perceptual scaling: sol(1.0) → 1.0
    renderRadius = Universe::STAR_RADIUS_REFERENCE_RADIUS * t;
    renderRadius = std::clamp(renderRadius, Universe::STAR_RADIUS_MIN, Universe::STAR_RADIUS_MAX);
}


double Star::getSolarRadius() const {
    return this->getRadius() / Stars::Units::SOLAR_RADIUS;
}

double Star::getSolarLuminocity() const {
    return this->getLuminosity() / Stars::Units::SOLAR_LUMINOSITY;
}

double Star::getSolarMass() const {
    return this->getMass() / Stars::Units::SOLAR_MASS;
}

/**
 * @author Filip Jansson
 * @brief gets the distance from the star to the sun
 * @return double Distance in light years
 * */
double Star::getDistance() const {
    return this->position->getDistance();
}
