#ifndef ZOOMSLIDER_H
#define ZOOMSLIDER_H
#include <QWidget>
#include <QVBoxLayout>
#include "zoom/zoom.h"

class ZoomSlider : public QWidget {
    Q_OBJECT
public:
    explicit ZoomSlider(QWidget *parent = nullptr);
signals:
    void zoomSliderSlid(int zoomValue);
    void zoomSliderUpdate(int value);
public slots:
    void onZoomUpdate(int value);
private:
    QVBoxLayout *layout;
    Zoom *zoomSlider;
};
#endif
