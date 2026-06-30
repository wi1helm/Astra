#include "starsidebar.h"
#include <cmath>
#include <QPainter>
#include <QtCharts/QValueAxis>
#include <QMessageBox>
#include <QDebug>
#include "position/equatorialposition.h"

/**
 * @authors Filip Jansson, Linus Brehm, Wilhelm Lidblad Jerrestål, Andreas Claesson, Felicia Johansson
 * @brief Initilizes the information boxes and puts them into the hud container.
 * @param Controller&, QWidget
 **/
StarSidebar::StarSidebar(Controller& controller, QWidget *parent)
    : QWidget{parent}, controller(controller)
{
    QVBoxLayout* outerLayout = new QVBoxLayout(this);
    outerLayout->setContentsMargins(10, 10, 10, 10);

    QWidget* container = new QWidget(this);
    container->setStyleSheet(
        "QWidget { background-color: #0d0d0f; border: 1px solid #2a2a2e; border-radius: 12px; }"
        "QLabel  { border: none; color: #e0e0e0; font-size: 12px; padding: 6px 0; }"
        );

    this->layout = new QVBoxLayout(container);
    this->layout->setContentsMargins(5, 5, 5, 5);
    this->layout->setSpacing(1);
    nameLabel = new QLabel(container);
    favButton = new FavoriteButton(controller, container, QSize(10,10));
    spectralClassLabel = new QLabel(container);
    massLabel = new QLabel(container);
    diameterLabel = new QLabel(container);
    colorLabel = new QLabel(container);
    luminosityLabel = new QLabel(container);
    distanceFromSun = new QLabel(container);
    positionLabel = new QLabel(container);

    nameLabel->setStyleSheet("color: #f0f0f0; font-size: 16px; font-weight: 500; border: none;");



    QHBoxLayout* headerRow = new QHBoxLayout();
    headerRow->addWidget(nameLabel);
    headerRow->addStretch();
    headerRow->addWidget(favButton);

    QFrame* line = new QFrame(container);
    line->setFrameShape(QFrame::HLine);
    line->setStyleSheet("border: none; border-top: 1px solid #2a2a2e;");
    this->layout->addLayout(headerRow);
    this->layout->addWidget(line);
    this->layout->addWidget(spectralClassLabel);
    this->layout->addWidget(massLabel);
    this->layout->addWidget(diameterLabel);
    this->layout->addWidget(colorLabel);
    this->layout->addWidget(luminosityLabel);
    this->layout->addWidget(distanceFromSun);
    this->layout->addWidget(positionLabel);

    chartView = new QChartView(container);
    chartView->setRenderHint(QPainter::Antialiasing);
    chartView->setMinimumHeight(180);
    chartView->setStyleSheet("border: none;");
    QChart* emptyChart = new QChart();
    emptyChart->setBackgroundBrush(QBrush(QColor("#0d0d0f")));
    emptyChart->legend()->hide();
    chartView->setChart(emptyChart);
    this->layout->addWidget(chartView);
    this->layout->addStretch();

    outerLayout->addWidget(container);
    this->setFixedSize(430, 430);
    this->setLayout(outerLayout);

}
/**
 * @author Felicia Johansson, Wilhelm Lindblad Jerrestål, Filip Jansson
 * @brief gets info from the selected star and displays it on the sidebar
 */
void StarSidebar::openInfo()
{
    Star* star = controller.getStarManager()->getSelected();

    if(!star) return;
    // Check if user is admin and adds ID to the name if that is the case.
    Account* account = controller.getSessionManager()->getCurrentAccount();
    if(account && account->getRole() == Accounts::Role::Admin){
        nameLabel->setText(star->getName() + " ID: " + QString::number(star->getId()));
    }
    else{
        nameLabel->setText(star->getName());
    }

    favButton->setStar(star);

    nameLabel->setToolTip(star->getName());

    spectralClassLabel->setText("Spectral class: " + star->getSpectralClass());

    massLabel->setText("Mass: " + QString::number(star->getSolarMass()));

    diameterLabel->setText("Diameter: " + QString::number(star->getSolarRadius(), 'f', 2));

    QColor color = star->getColor();

    colorLabel->setText(QString("Color: <span style='color: black; background-color: %1;'>%1</span>").arg(color.name()));

    luminosityLabel->setText("Luminosity: " + QString::number(star->getSolarLuminocity()));

    distanceFromSun->setText("Distance from sun: " + QString::number(star->getDistance()));

    if (auto* eq = dynamic_cast<const EquatorialPosition*>(star->getPosition())) {
        positionLabel->setText(QString("Position: Ra %1°, Dec %2°")
                                   .arg(eq->getRa(),  0, 'f', 4)
                                   .arg(eq->getDec(), 0, 'f', 4));
    } else {
        QVector3D v = star->getPosition()->toVector();
        positionLabel->setText(QString("Position: X %1, Y %2, Z %3")
                                   .arg(v.x(), 0, 'f', 2)
                                   .arg(v.y(), 0, 'f', 2)
                                   .arg(v.z(), 0, 'f', 2));
    }

    spectralChart();

    this->show();
}

/**
 * @author Filip Jansson
 * @brief StarSidebar::spectralChart creates chart for selected star showing the spectral distribution
 */
void StarSidebar::spectralChart(){
    Star* star = controller.getStarManager()->getSelected();

    // --- Parse full spectral class (e.g. "G2V", "dM4", "M1.0V", "A0IV-Vnn") ---
    QString raw = star->getSpectralClass().trimmed();

    // Strip known prefixes: d, g, sg, D
    static const QStringList prefixes = { "sg", "d", "g", "D" };
    for (const QString& p : prefixes) {
        if (raw.startsWith(p) && raw.size() > p.size() && raw[p.size()].isUpper()) {
            raw = raw.mid(p.size());
            break;
        }
    }

    // Extract spectral type letter
    static const QString validTypes = "OBAFGKMLTY";
    QChar spectralType = raw.isEmpty() || !validTypes.contains(raw[0]) ? 'G' : raw[0];
    raw = raw.mid(1);

    // Extract decimal or integer subtype (e.g. "2", "1.0", "2.5")
    double subtype = 5.0;
    QRegularExpression subtypeRx("^(\\d+(?:\\.\\d+)?)");
    auto subtypeMatch = subtypeRx.match(raw);
    if (subtypeMatch.hasMatch()) {
        subtype = subtypeMatch.captured(1).toDouble();
        raw = raw.mid(subtypeMatch.capturedLength());
    }

    // Extract luminosity class (e.g. "V", "IV", "IV-V" -> take first part)
    QString luminosityClass = "V";
    QRegularExpression lumRx("^([IV\\-]+)");
    auto lumMatch = lumRx.match(raw);
    if (lumMatch.hasMatch())
        luminosityClass = lumMatch.captured(1).split('-').first();

    // --- Temperature lookup ---
    struct TempRange { double hot; double cool; };
    QMap<QChar, TempRange> tempRanges = {
        { 'O', { 50000, 32000 } },
        { 'B', { 30000, 10000 } },
        { 'A', {  9750,  7500 } },
        { 'F', {  7200,  6000 } },
        { 'G', {  5900,  5200 } },
        { 'K', {  5100,  3900 } },
        { 'M', {  3850,  2400 } },
        { 'L', {  2400,  1400 } },
        { 'T', {  1400,   700 } },
        { 'Y', {   700,   300 } }
    };
    QMap<QString, double> lumFactor = {
        { "VI",  1.05 }, { "V",  1.00 }, { "IV", 0.97 },
        { "III", 0.94 }, { "II", 0.90 }, { "Ib", 0.85 }, { "Ia", 0.80 }
    };

    double temp = 5500.0;
    if (tempRanges.contains(spectralType)) {
        TempRange range = tempRanges[spectralType];
        double t = qBound(0.0, subtype / 9.0, 1.0);
        temp = range.hot + t * (range.cool - range.hot);
        temp *= lumFactor.value(luminosityClass, 1.0);
    }

    // --- Planck blackbody over fixed range 100-3000nm ---
    const double h  = 6.626e-34;
    const double c  = 3.0e8;
    const double kb = 1.381e-23;

    QVector<QPair<double,double>> pts;
    double maxVal = 0.0;
    for (int wl = 100; wl <= 3000; wl += 5) {
        double lambda   = wl * 1e-9;
        double exponent = h * c / (lambda * kb * temp);
        double B = (exponent < 700)
                       ? (2.0 * h * c * c / std::pow(lambda, 5)) / (std::exp(exponent) - 1.0)
                       : 0.0;
        pts.append({(double)wl, B});
        if (B > maxVal) maxVal = B;
    }

    // Normalize to visible range (380-700nm) so peak position differs per star type
    double visMax = 0.0;
    for (auto& p : pts)
        if (p.first >= 380 && p.first <= 700)
            visMax = qMax(visMax, p.second);
    double normVal = visMax > 0 ? visMax : maxVal;

    QLineSeries* curve    = new QLineSeries();
    QLineSeries* baseline = new QLineSeries();
    for (auto& p : pts) {
        double y = normVal > 0 ? qMin(p.second / normVal, 5.0) : 0.0;
        curve->append(p.first, y);
        baseline->append(p.first, 0.0);
    }

    QAreaSeries* area = new QAreaSeries(curve, baseline);
    QColor starColor = star->getColor();
    area->setPen(QPen(starColor, 1));
    area->setBrush(QBrush(QColor(starColor.red(), starColor.green(), starColor.blue(), 80)));

    // Visible light band (380-700nm)
    QLineSeries* visTop = new QLineSeries();
    QLineSeries* visBot = new QLineSeries();
    for (int wl = 380; wl <= 700; wl += 5) {
        visTop->append(wl, 1.5);
        visBot->append(wl, 0.0);
    }
    QAreaSeries* visibleBand = new QAreaSeries(visTop, visBot);
    visibleBand->setBrush(QBrush(QColor(255, 255, 255, 12)));
    visibleBand->setPen(Qt::NoPen);

    QChart* chart = new QChart();
    chart->addSeries(area);
    chart->addSeries(visibleBand);
    chart->setBackgroundBrush(QBrush(QColor(13,13,15)));
    chart->setTitleBrush(QBrush(Qt::white));
    chart->setTitleFont(QFont("Arial", 8));
    chart->setTitle("Spectral Distribution");
    chart->setMargins(QMargins(4, 4, 4, 4));
    chart->legend()->hide();
    chart->createDefaultAxes();

    auto* xAxis = chart->axes(Qt::Horizontal).first();
    xAxis->setTitleText("Wavelength (nm)");
    xAxis->setLabelsColor(Qt::white);
    xAxis->setTitleBrush(QBrush(Qt::white));
    xAxis->setGridLineColor(QColor(42,42,46));
    static_cast<QAbstractAxis*>(xAxis)->setLinePenColor(QColor(42,42,46));

    auto* yAxis = chart->axes(Qt::Vertical).first();
    yAxis->setTitleText("Intensity");
    yAxis->setLabelsColor(Qt::white);
    yAxis->setTitleBrush(QBrush(Qt::white));
    yAxis->setGridLineColor(QColor(42,42,46));
    static_cast<QAbstractAxis*>(yAxis)->setLinePenColor(QColor(42,42,46));

    // Attach visible band to axes
    visibleBand->attachAxis(xAxis);
    visibleBand->attachAxis(yAxis);

    chartView->setChart(chart);
}

FavoriteButton* StarSidebar::getFavoriteButton() {
    return this->favButton;
}
