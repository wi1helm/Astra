#ifndef ZOOM_H
#define ZOOM_H

#include <QWidget>
#include <QSlider>

namespace Ui {
class Zoom;
}

class Zoom : public QWidget
{
    Q_OBJECT

public:
    explicit Zoom(QWidget *parent = nullptr);
    ~Zoom();

private:
    Ui::Zoom *ui;
public slots:
    void zoomWhatValue(int value);
signals:
    void zoomScrolled(int value);
    void zoomUpdated(int value);
};

#endif // ZOOM_H
