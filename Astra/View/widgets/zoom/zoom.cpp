#include "zoom.h"
#include "ui_zoom.h"

Zoom::Zoom(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Zoom)
{
    ui->setupUi(this);

    this->setMinimumWidth(40);
    this->setStyleSheet(
        "background: rgba(255, 255, 255, 10);"
        "border: 2px solid #353535;"
        "border-radius: 5px;"
        "padding: 3px;"
        );

    ui->scrollZoom->setStyleSheet(R"(
    QScrollBar:vertical {
        background: transparent;
        width: 14px;
        border-radius: 3px;
        margin: 20px 0px 20px 0px;
    }
    QScrollBar::handle:vertical {
        background: rgba(255, 255, 255, 160);
        border-radius: 3px;
        min-height: 20px;
    }
    QScrollBar::handle:vertical:hover {
        background: rgba(255, 255, 255, 230);
    }
    QScrollBar::handle:vertical:pressed {
        background: rgba(255, 255, 255, 255);
    }
    QScrollBar::add-line:vertical {
        background: rgba(255, 255, 255, 120);
        height: 20px;
        subcontrol-position: bottom;
        subcontrol-origin: margin;
        border-radius: 3px;
    }
    QScrollBar::add-line:vertical:hover {
        background: rgba(255, 255, 255, 200);
    }
    QScrollBar::sub-line:vertical {
        background: rgba(255, 255, 255, 120);
        height: 20px;
        subcontrol-position: top;
        subcontrol-origin: margin;
        border-radius: 3px;
    }
    QScrollBar::sub-line:vertical:hover {
        background: rgba(255, 255, 255, 200);
    }
    QScrollBar::add-page:vertical,
    QScrollBar::sub-page:vertical {
        background: none;
    }
    )");

    connect(ui->scrollZoom, &QScrollBar::valueChanged, this, &Zoom::zoomScrolled);
    connect(this, &Zoom::zoomUpdated, ui->scrollZoom, &QScrollBar::setValue);
}

Zoom::~Zoom()
{
    delete ui;
}

void Zoom::zoomWhatValue(int value)
{
    // handle zoom value here
    emit zoomUpdated(value);
}
