#include "galaxy.h"
#include <QCursor>
#include <QtQml>
#include <QQuickItem>
#include "star/starinstancer.h"
#include "position/cartesianposition.h"
#include <QtConcurrent>
/**
 * @brief Constructs the Galaxy widget.
 *
 * This widget contains a Qt3DWindow embedded in a QWidget.
 * It sets up the 3D scene, camera, and initial stars.
 *
 * @param parent The parent QWidget of this Galaxy widget.
 *
 * @author Wilhelm Lidblad Jerrestål
 */

Galaxy::Galaxy(Controller &controller, QWidget *parent)
    : QQuickWidget{parent}, controller(controller)
{
    QSurfaceFormat format;
    format.setDepthBufferSize(24);
    format.setStencilBufferSize(8);
    setFormat(format);

    qmlRegisterType<StarInstancer>("Galaxy", 1, 0, "StarInstancer");

    engine()->rootContext()->setContextProperty("instancer", &instancer);
    engine()->rootContext()->setContextProperty("galaxy", this);

    setSource(QUrl("qrc:/qml/galaxy.qml"));
    setResizeMode(QQuickWidget::SizeRootObjectToView);

    setClearColor(Qt::gray);

    setCursor(QCursor(QPixmap(":/icons/rocket_icon.png"), -1, -1));
}
/**
 * @brief renders a list of stars at thier positions using the starInstancer
 *
 * runs it async to not block ui thread during startup when computing heavy stuff.
 *
 * @param a list of stars
 *
 * @author Wilhelm Lidblad Jerrestål
 */
void Galaxy::render(const QList<Star*> &stars)
{
    if (stars.empty()) return;
    //copy stars so no thread stuff issue bla bla
    QList<Star*> input = stars;
    emit setLoadingText("Loading Stars");
    (void) QtConcurrent::run([this, input]() {
        renderList.clear();
        inverseRenderList.clear();

        QList<Star*> sorted = input;

        std::sort(sorted.begin(), sorted.end(), [](const Star* a, const Star* b) {
            if (!a || !b) return false;
            return a->getPosition()->getDistance() < b->getPosition()->getDistance();
        });

        QVector<Star*> processed;

        // for stars in sorted
        for (Star* star : sorted)
        {
            if (!star) continue;

            // if we already have a render pos we dont need to recact it
            if (star->getRenderPosition() == nullptr)
            {
                qDebug() << "Found star with name" << star->getName() << "som överlappar";
                star->computeRender();

                QVector3D pos = star->getRenderPosition()->toVector();
                float radiusA = float(star->getRenderRadius());

                // we say we have no overlap in the begining if we find move
                bool isThereAnyOverlap = true;
                int maxIterations = 50;

                // while its true and not reacheing max iter
                while (isThereAnyOverlap && maxIterations-- > 0) {
                    isThereAnyOverlap = false;

                    // check for other stars that have already been added to renderList
                    for (Star* other : processed) {
                        if (other->getRenderPosition() == nullptr) continue;

                        QVector3D otherPos = other->getRenderPosition()->toVector();
                        float radiusB = float(other->getRenderRadius());

                        // distance between a and b
                        QVector3D delta = pos - otherPos;
                        float distance = delta.length();

                        // the min dist we need to move
                        float minDistance = radiusA + radiusB + std::max(radiusA/radiusB, radiusB/radiusA);

                        // if min distance is higher then distance they overlap
                        if (distance < minDistance) {
                            isThereAnyOverlap = true;

                            QVector3D diretion = (distance > 0.0f) ? delta / distance : QVector3D(1, 0, 0);

                            // push them appart in the diration theey overlap most.
                            float push = minDistance - distance;
                            float snappedPush = std::ceil(push / radiusA) * radiusA;

                            pos += diretion * snappedPush;
                        }
                    }
                }

                // set pos
                star->setRenderPosition(new CartesianPosition(pos));
            }

            processed.append(star);
        }
        // back to GUI thread
        QMetaObject::invokeMethod(this, [this, processed]() {

            renderList.clear();
            inverseRenderList.clear();

            for (Star* star : processed)
            {
                inverseRenderList[star] = renderList.size();
                renderList.append(star);
            }

            // send list for gpu fixing
            instancer.render(renderList);

            qDebug() << "rendered" << renderList.size() << "stars";
            emit doneRendering();
        }, Qt::QueuedConnection);

    });
}
/**
 * @brief select a star. function select a star, for now opens info for that star
 * @param a star
 *
 * @author Wilhelm Lidblad Jerrestål
 */
void Galaxy::selectStar(const Star* star) {
    // do this to not cast nullptr as selecing nothing is a valid thing i think
    if(!star){
        this->controller.getStarManager()->setSelected(nullptr);
        return;
    }

    this->controller.getStarManager()->setSelected(const_cast<Star*>(star));
    emit openInfo();
}
/**
 * @brief a method to moveTo or star orbiting a star.
 *
 * @param a star object
 *
 * @author Wilhelm Lidblad Jerrestål
 */
void Galaxy::orbitStar(const Star* star) {
    QObject* controller = rootObject()->findChild<QObject*>("camController");
    if (!controller) return;
    QVector3D origin = star->getRenderPosition()->toVector();

    double radius = std::max(Stars::Orbit::STANDARD_ORBIT_FROM_STAR, star->getRenderRadius() * Stars::Orbit::ORBIT_PADDING_MULTIPLE);

    // orbit the star origin
    this->orbitPoint(origin, radius);
}
/**
 * @brief a method to moveTo or star orbiting a point.
 *
 * @param a 3d vector
 *
 * @author Wilhelm Lidblad Jerrestål
 */
void Galaxy::orbitPoint(const QVector3D position, double radius) {
    QObject* camController = rootObject()->findChild<QObject*>("camController");
    if (!camController) return;

    QVector3D origin = position;

    QMetaObject::invokeMethod(
        camController,
        "setOrbit",
        Q_ARG(QVariant, QVariant::fromValue(origin)),
        Q_ARG(QVariant, QVariant::fromValue(radius))
        );
}
/**
 * @brief set the zoom level camera
 * @param a radius from a point
 *
 * @author Wilhelm Lidblad Jerrestål
 */
void Galaxy::setZoom(double offset, const bool perspectiveButtonCall) {
    QObject* camController = rootObject()->findChild<QObject*>("camController");
    if (!camController) return;

    bool povMode = camController->property("povMode").toBool();

    if (perspectiveButtonCall) {
        povMode = !povMode;
        if (!povMode) {
            QMetaObject::invokeMethod(camController, "exitPovMode");
            offset = Stars::Orbit::DEFAULT_MIN_ZOOM; // reset to a sensible default offset
        } else {
            QMetaObject::invokeMethod(camController, "enterPovMode");
        }
    }

    offset = std::max(0.0, offset);
    double actualRadius = currentMinZoom() + offset;

    QMetaObject::invokeMethod(camController, "setRadius",
                              Q_ARG(QVariant, QVariant::fromValue(actualRadius)));
}

/**
 * @brief a method to change how the camera is set up. more like an api
 *
 * @param a 3d vector for the posint the camera resolvs around, the radius at where its at the yaw and pitch around the origin
 *
 * @author Wilhelm Lidblad Jerrestål
 */
void Galaxy::setCamera(const QVector3D origin, const double radius, const double yaw, const double pitch) {
    QObject* camController = rootObject()->findChild<QObject*>("camController");
    if (!camController) return;

    QMetaObject::invokeMethod(
        camController,
        "setState",
        Q_ARG(QVariant, QVariant::fromValue(origin)),
        Q_ARG(QVariant, QVariant::fromValue(radius)),
        Q_ARG(QVariant, QVariant::fromValue(yaw)),
        Q_ARG(QVariant, QVariant::fromValue(pitch))
    );
}
/**
 * @brief method that happens when a star is clicked inside qml
 *
 * @param the instance index of the star clicked
 *
 * @author Wilhelm Lidblad Jerrestål & Felicia
 */
Q_INVOKABLE void Galaxy::onStarClicked(int index) {

    if(index < 0|| index >= renderList.size())
    {
        qDebug() << "index out of range: "<< index;
        return;
    }

    const Star* star = this->renderList.value(index, nullptr);
    if (!star) return;
    this->selectStar(star);
}
/**
 * @brief method that happens when a star is double clicked inside qml
 *
 * @param the instance index of the star clicked
 *
 * @author Wilhelm Lidblad Jerrestål & Felicia
 */
Q_INVOKABLE void Galaxy::onStarDoubleClicked(int index) {

    if(index < 0|| index >= renderList.size())
    {
        qDebug() << "index out of range: "<< index;
        return;
    }

    const Star* star = this->renderList.value(index, nullptr);
    if (!star) return;
    this->orbitStar(star);
}

/**
 * @author Linus
 */
void Galaxy::updateZoom(int delta) {
    QObject* camController = rootObject()->findChild<QObject*>("camController");
    if (!camController) return;

    double minZoom = currentMinZoom();
    double radius  = camController->property("radius").toDouble();
    double offset  = std::max(0.0, radius - minZoom);

    double zoomSpeed = std::max(offset * 0.1, 25.0);
    offset -= (delta / 120.0) * zoomSpeed;
    offset = std::max(0.0, offset); // clamp — no going inside the star

    double newRadius = minZoom + offset;
    QMetaObject::invokeMethod(camController, "setRadius",
                              Q_ARG(QVariant, QVariant::fromValue(newRadius)));

    // Sync slider: map offset → 0–99
    int sliderVal = static_cast<int>(
        (offset / Stars::Orbit::MAX_ZOOM_OFFSET) * 99.0);
    sliderVal = std::clamp(sliderVal, 0, 99);
    emit zoomUpdateSlider(sliderVal);
}

double Galaxy::currentMinZoom() const {
    Star* selected = controller.getStarManager()->getSelected();
    if (selected && selected->getRenderPosition())
        return selected->getRenderRadius() + Stars::Orbit::STANDARD_ORBIT_FROM_STAR;
    return Stars::Orbit::DEFAULT_MIN_ZOOM;
}
