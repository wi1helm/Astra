#include "zoomslider.h"

/**
 * @author Linus, jag wilhelm ändrade position bara inge kod
 */
ZoomSlider::ZoomSlider(QWidget *parent)
    : QWidget(parent)
{
    layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addStretch();                        // pushes slider to vertical center or bottom
    zoomSlider = new Zoom(this);
    layout->addWidget(zoomSlider, 0, Qt::AlignRight);
    layout->addStretch();

    connect(zoomSlider, &Zoom::zoomScrolled, this, &ZoomSlider::zoomSliderSlid);
    connect(this, &ZoomSlider::zoomSliderUpdate, zoomSlider, &Zoom::zoomUpdated);
}

void ZoomSlider::onZoomUpdate(int value) {
    emit zoomSliderUpdate(value);
}
