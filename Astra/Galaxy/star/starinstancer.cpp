#include "starinstancer.h"
#include "constants.h"

StarInstancer::StarInstancer(QQuick3DObject* parent)
    : QQuick3DInstancing(parent)
{
    timer.start();
}

void StarInstancer::render(const QList<Star*> &stars) {
    buffer.clear();
    count = 0;

    for (const Star* star : stars) {

        if (!star)
            continue;

        if (!star->getRenderPosition())
            continue;

        QVector3D pos = star->getRenderPosition()->toVector();

        float radiusScale = float(star->getRenderRadius())/Universe::QUICK_DEFAULT_SPHERE_RADIUS;

        float spectralIndex = spectralMapping.value(star->getSpectralClass(), 0.0f);

        float logLum = std::log10(std::max(float(star->getRenderLuminosity()), 0.0001f));

        float brightness = std::clamp((logLum + 4.0f) / 10.0f, 0.0f, 1.0f);

        float time = float(timer.elapsed()) / 1000.0f;

        QVector4D customData(spectralIndex, brightness, time, 0.0f);

        auto entry = calculateTableEntry(pos, QVector3D(radiusScale, radiusScale, radiusScale), QVector3D(0,0,0), QColor("white"), customData);

        buffer += QByteArray(reinterpret_cast<const char*>(&entry), sizeof(entry));

        count++;
    }

    markDirty();
}

QByteArray StarInstancer::getInstanceBuffer(int *instanceCount)
{
    *instanceCount = count;
    return buffer;
}
