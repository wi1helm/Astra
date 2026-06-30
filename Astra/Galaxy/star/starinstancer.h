#pragma once

#include <QtQuick3D/QQuick3DInstancing>
#include <QElapsedTimer>
#include "objects/star.h"

class StarInstancer : public QQuick3DInstancing
{
    Q_OBJECT

public:
    explicit StarInstancer(QQuick3DObject* parent = nullptr);

    void render(const QList<Star*> &stars);

protected:
    QByteArray getInstanceBuffer(int *instanceCount) override;

private:
    const QHash<QString, float> spectralMapping = {
        {"A", 5.0f},
        {"B", 6.0f},
        {"F", 7.0f},
        {"G", 8.0f},
        {"K", 9.0f},

        {"L", 0.0f},
        {"M", 1.0f},
        {"O", 2.0f},
        {"T", 3.0f},
        {"Y", 4.0f}
    };

    QByteArray buffer;
    int count = 0;

    QElapsedTimer timer;
};
