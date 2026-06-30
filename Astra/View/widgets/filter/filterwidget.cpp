#include "filterwidget.h"
#include "ui_filterwidget.h"
#include <QtGui/qpainter.h>
#include <QtGui/qpainterpath.h>
#include <limits>

//Defaultlow for all low values
namespace {
    const QString defaultlow = "0";
}

FilterWidget::FilterWidget(Controller& controlref, QWidget *parent)
    : QWidget(parent, Qt::Popup| Qt::FramelessWindowHint)
    , ui(new Ui::FilterWidget)
    , controller(controlref)
{
    ui->setupUi(this);

    setAttribute(Qt::WA_TranslucentBackground, true);
    setStyleSheet("background: transparent;");





    //Spectral class uses like, so we set it to true and change behaviour accordingly until a better solution is found
    spectralclass = "";
    isspectralclassfiltered = true;

    //Connect to see if user interacts, and change bools
    isdiameterfiltered = ismassfiltered = isdistancefiltered = israfiltered =
        isdecfiltered = isluminosicytfiltered = false;

    connect(ui->le_Diameter_min, &QLineEdit::textEdited, this, [&]() {isdiameterfiltered = true;});
    connect(ui->le_Diameter_max, &QLineEdit::textEdited, this, [&]() {isdiameterfiltered = true;});

    connect(ui->le_mass_min, &QLineEdit::textEdited, this, [&]() {ismassfiltered = true;});
    connect(ui->le_mass_max, &QLineEdit::textEdited, this, [&]() {ismassfiltered = true;});

    connect(ui->le_dist_min, &QLineEdit::textEdited, this, [&]() {isdistancefiltered = true;});
    connect(ui->le_dist_max, &QLineEdit::textEdited, this, [&]() {isdistancefiltered = true;});

    connect(ui->ra_min, &QLineEdit::textEdited, this, [&]() {israfiltered = true;});
    connect(ui->ra_max, &QLineEdit::textEdited, this, [&]() {israfiltered = true;});

    connect(ui->dec_min, &QLineEdit::textEdited, this, [&]() {isdecfiltered = true;});
    connect(ui->dec_max, &QLineEdit::textEdited, this, [&]() {isdecfiltered = true;});

    connect(ui->luminosity_min, &QLineEdit::textEdited, this, [&]() {isluminosicytfiltered = true;});
    connect(ui->luminosity_max, &QLineEdit::textEdited, this, [&]() {isluminosicytfiltered = true;});

    //Fill in Combobox (Spectral class selection box) with the spectral classes
    connect(controller.getStarManager(), &StarManager::render, this, [this]() {
        spectralClassFilter();
    });

    applyStyle();
}

void FilterWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    int arrowX = 20; // justera så den pekar mot knappen
    int arrowW = 14;
    int arrowH = 10;

    QPainterPath path;

    // Pilen
    path.moveTo(arrowX, 0);
    path.lineTo(arrowX - arrowW / 2, arrowH);
    path.lineTo(arrowX + arrowW / 2, arrowH);
    path.closeSubpath();

    // Rektangeln under pilen
    QPainterPath body;
    body.addRoundedRect(QRectF(0, arrowH, width(), height() - arrowH), 10, 10);

    path = path.united(body);

    painter.fillPath(path, QColor(0x0d0d0f));
    painter.setPen(QPen(QColor(0x2a2a2e), 1));
    painter.drawPath(path);
}

FilterWidget::~FilterWidget()
{
    delete ui;
}

void FilterWidget::spectralClassFilter(){
    QComboBox *spectralClassFilter = ui->Spectralclass_selection;
    spectralClassFilter->clear();
    spectralClassFilter->addItem("All");


    auto makeColorIcon = [](QColor color) -> QIcon {
        QPixmap px(16, 16);
        px.fill(color);
        return QIcon(px);
    };

    QMap<QString, QColor> classColors;
    for(Star* star : controller.getStarManager()->getStars()){
        QString sc = star->getSpectralClass().left(1).toUpper();
        if(!classColors.contains(sc))
            classColors.insert(sc, star->getColor());
    }

    for(auto it = classColors.begin(); it != classColors.end(); it++){
        spectralClassFilter->addItem(makeColorIcon(it.value()), it.key());
    }
}


void FilterWidget::on_b_apply_filters_clicked() {
    //Get all stars and rerender them based on current filters
    QVector<QString> type{Stars::Col::Diameter,
                          Stars::Col::Mass,
                          Stars::Col::Distance,
                          Stars::Col::Ra,
                          Stars::Col::Dec,
                          Stars::Col::Luminosity};
    QVector<QString> filter{getDiameterMin(), getDiameterMax(),
                            getMassMin(), getMassMax(),
                            getDistMin(), getDistMax(),
                            getRaMin(), getRaMax(),
                            getDecMin(), getDecMax(),
                            getLuminosityMin(), getLuminosityMax()};

    if(this->isSpectralClassFiltered()) {
        type.push_back(Stars::Col::SpectralClass);
        filter.push_back("static");
        filter.push_back(this->getSpectralClass());
    }

    //Send signal to galaxy to render
    QList<Star*> stars = controller.getStarManager()->search("", type, filter);
    emit FilterToRender(stars);
}

void FilterWidget::toggle(QPoint pos){
    if(isVisible()){
        hide();
    }else {
        move(pos);
        show();
    }
};

//Return diameter min if no edit has been made to LineEdit
// inte så lätt läsliga
QString FilterWidget::getDiameterMin() const {
    const QString input = ui->le_Diameter_min->text().trimmed();

    if (input.isEmpty()) return defaultlow;

    double solarRadius = input.toDouble();

    double meters = solarRadius * Stars::Units::SOLAR_RADIUS;

    return QString::number(meters);
}

QString FilterWidget::getDiameterMax() const {
    const QString input = ui->le_Diameter_max->text().trimmed();

    if (input.isEmpty()) return QString::number(std::numeric_limits<double>::max());

    double solarRadius = input.toDouble();

    double meters = solarRadius * Stars::Units::SOLAR_RADIUS;

    return QString::number(meters);
}


QString FilterWidget::getMassMin() const {
    const QString input = ui->le_mass_min->text().trimmed();

    if (input.isEmpty())
        return defaultlow;

    double solarMass = input.toDouble();

    double kg = solarMass * Stars::Units::SOLAR_MASS;

    return QString::number(kg);
}

QString FilterWidget::getMassMax() const {
    const QString input = ui->le_mass_max->text().trimmed();

    if (input.isEmpty()) return QString::number(std::numeric_limits<double>::max());

    double solarMass = input.toDouble();

    double kg = solarMass * Stars::Units::SOLAR_MASS;

    return QString::number(kg);
}
QString FilterWidget::getDistMin() const {
    const QString inputValue = ui->le_dist_min->text().trimmed();
    return inputValue.isEmpty() ? defaultlow : inputValue;
}

QString FilterWidget::getDistMax() const {
    QString Default = QString::number(std::numeric_limits<short>::max());
    const QString inputValue = ui->le_dist_max->text().trimmed();
    return inputValue.isEmpty() ? Default : inputValue;
}

QString FilterWidget::getLuminosityMin() const {
    const QString input = ui->luminosity_min->text().trimmed();

    if (input.isEmpty()) return defaultlow;

    double solarLuminosity = input.toDouble();

    double watts = solarLuminosity * Stars::Units::SOLAR_LUMINOSITY;

    return QString::number(watts);
}

QString FilterWidget::getLuminosityMax() const {
    const QString input = ui->luminosity_max->text().trimmed();

    if (input.isEmpty()) return QString::number(std::numeric_limits<double>::max());

    double solarLuminosity = input.toDouble();

    double watts = solarLuminosity * Stars::Units::SOLAR_LUMINOSITY;

    return QString::number(watts);
}

QString FilterWidget::getRaMin() const {
    const QString inputValue = ui->ra_min->text().trimmed();
    return inputValue.isEmpty() ? defaultlow : inputValue;
}

QString FilterWidget::getRaMax() const {
    QString Default = QString::number(std::numeric_limits<short>::max());
    const QString inputValue = ui->ra_max->text().trimmed();
    return inputValue.isEmpty() ? Default : inputValue;
}

QString FilterWidget::getDecMin() const {
    //dec min goes into negatives, so a negative short for min value is used
    QString Default = QString::number(std::numeric_limits<short>::min());
    const QString inputValue = ui->dec_min->text().trimmed();
    return inputValue.isEmpty() ? Default : inputValue;
}

QString FilterWidget::getDecMax() const {
    QString Default = QString::number(std::numeric_limits<short>::max());
    const QString inputValue = ui->dec_max->text().trimmed();
    return inputValue.isEmpty() ? Default : inputValue;
}

QString FilterWidget::getSpectralClass() const {
    QString spectralclass = ui->Spectralclass_selection->currentText();
    if(spectralclass == "All")
        spectralclass = "";
    return spectralclass;
}


void FilterWidget::applyStyle()
{
    setStyleSheet(R"(
        FilterWidget {
            background-color: #0d0d0f;
            border: 1px solid #2a2a2e;
            border-radius: 10px;
        }

        QWidget {
            color: #e0e0e0;
            font-size: 12px;
        }

        QLabel {
            color: #8b949e;
            font-size: 11px;
            font-weight: 600;
        }

        QLineEdit {
            background-color: #0d1117;
            color: #e0e0e0;
            border: 1px solid #2a2a2e;
            border-radius: 6px;
            padding: 4px 8px;
        }

        QLineEdit:focus {
            border-color: #388bfd;
        }

        QPushButton {
            background-color: #388bfd;
            color: #0d1117;
            border: none;
            border-radius: 6px;
            font-weight: bold;
            padding: 4px 10px;
        }

        QPushButton:hover {
            background-color: #58a6ff;
        }

        QPushButton:pressed {
            background-color: #1f6feb;
        }

        QComboBox {
            background-color: #111318;
            color: #e0e0e0;
            border: 1px solid #21262d;
            border-radius: 6px;
            padding: 4px 8px;
        }

        QComboBox:hover {
            border-color: #8b949e;
        }

        QComboBox::drop-down {
            border: none;
        }

        QComboBox QAbstractItemView {
            background-color: #1a1a22;
            color: #e0e0e0;
            selection-background-color: #2a2a3e;
            border: 1px solid #2a2a2e;
        }
    )");
}
