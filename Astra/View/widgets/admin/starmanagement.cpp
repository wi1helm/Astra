#include "starmanagement.h"
#include "ui_starmanagement.h"

StarManagement::StarManagement(IController &controller, bool deleteOnClose, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::StarManagement)
    , controller(controller)
{
    ui->setupUi(this);
    if(deleteOnClose)
        this->setAttribute(Qt::WA_DeleteOnClose);

    //Connect to ui functions
    connect(ui->b_addstar, &QPushButton::clicked, this, &StarManagement::onAddStarClicked);
    connect(ui->b_changestar, &QPushButton::clicked, this, &StarManagement::onChangeStarClicked);
    connect(ui->b_removestar, &QPushButton::clicked, this, &StarManagement::onRemoveStarClicked);
}

StarManagement::~StarManagement()
{
    delete ui;
}

void StarManagement::onAddStarClicked() {
    //Add star based on input parameters
    QString name = ui->le_name->text();
    QString solarDiameter = ui->le_diameter->text();
    QString ra = ui->le_ra->text();
    QString dec = ui->le_dec->text();
    QString spectral = ui->le_spectral_class->text();
    QString solarMass = ui->le_mass->text();
    QString distance = ui->le_distance->text();
    QString solarLuminosity = ui->luminosity->text();

    double diameter = solarDiameter.toDouble() * Stars::Units::SOLAR_RADIUS;
    double mass = solarMass.toDouble() * Stars::Units::SOLAR_MASS;
    double luminosity = solarLuminosity.toDouble() * Stars::Units::SOLAR_LUMINOSITY;

    bool added = controller.getStarManager()->addStar(name, diameter, ra.toDouble(), dec.toDouble(), distance.toDouble(), mass, spectral, Qt::red, luminosity);
    if(!added) {
        ui->te_errorbox->setText("Failed to add star");
    } else {
        ui->te_errorbox->setText("Star successfully added");

        QList<Star*> stars = controller.getStarManager()->getStars();
        emit renderChange(stars);
    }
}

void StarManagement::onChangeStarClicked() {
    //Create vectors with the information to be changed, name can only be changed when ID is filled in
    QVector<QString> column;
    QVector<QString> values;

    QString name = ui->le_name->text().trimmed();
    QString solarDiameter = ui->le_diameter->text().trimmed();
    QString ra = ui->le_ra->text().trimmed();
    QString dec = ui->le_dec->text().trimmed();
    QString spectral = ui->le_spectral_class->text().trimmed();
    QString solarMass = ui->le_mass->text().trimmed();
    QString distance = ui->le_distance->text().trimmed();
    QString solarLuminosity = ui->luminosity->text().trimmed();
    // get it in meters
    double meterDiameter = solarDiameter.toDouble() * Stars::Units::SOLAR_RADIUS * 2;
    double kiloMass = solarMass.toDouble() * Stars::Units::SOLAR_MASS;
    double wattsluminosity = solarLuminosity.toDouble() * Stars::Units::SOLAR_LUMINOSITY;
    // turn back into string
    QString diameter = QString::number(meterDiameter);
    QString mass = QString::number(kiloMass);
    QString luminosity = QString::number(wattsluminosity);

    //Probably a better way to do this but, lots of ifs
    if(!name.isEmpty()) {
        column.push_back(Stars::Col::Name);
        values.push_back(name);
    }
    if(!solarDiameter.isEmpty()) {
        column.push_back(Stars::Col::Diameter);
        values.push_back(diameter);
    }
    if(!ra.isEmpty()) {
        column.push_back(Stars::Col::Ra);
        values.push_back(ra);
    }
    if(!dec.isEmpty()) {
        column.push_back(Stars::Col::Dec);
        values.push_back(dec);
    }
    if(!spectral.isEmpty()) {
        column.push_back(Stars::Col::SpectralClass);
        values.push_back(spectral);
    }
    if(!distance.isEmpty()) {
        column.push_back(Stars::Col::Distance);
        values.push_back(distance);
    }
    if(!solarMass.isEmpty()) {
        column.push_back(Stars::Col::Mass);
        values.push_back(mass);
    }
    if(!solarLuminosity.isEmpty()) {
        column.push_back(Stars::Col::Luminosity);
        values.push_back(luminosity);
    }
    //Change by ID if that setting is filled in
    if(!ui->le_ID->text().trimmed().isEmpty()) {
        if(!controller.getStarManager()->changeStar(ui->le_ID->text().trimmed().toULongLong(), column, values)) {
            ui->te_errorbox->setText("Failed to change star by ID");
            return;
        } else {
            ui->te_errorbox->setText("Successfully changed star by ID");
            QList<Star*> stars = controller.getStarManager()->getStars();
            emit renderChange(stars);
            return;
        }
    }

    //Find duplicates based on name, it has to be exact name
    QList<Star*> dupes = controller.getStarManager()->getDupliceStars(ui->le_name->text().trimmed());
    if(!dupes.isEmpty()) {
        //Handle duplicates by writing their info in the errorbox
        //ID, Name, and distance most important I would guess
        QString info = "";
        for(int i = 0; i < dupes.size(); i++) {
            info += "Starname: " + dupes.at(i)->getName() + "\n";
            info += "ID: " + QString::number(dupes.at(i)->getId()) + "\n";
            info += "Distance: " + QString::number(dupes.at(i)->getPosition()->getDistance()) + "\n\n";
        }
        info += "Change desired star by ID, note that name will change if that box is filled in";
        ui->te_errorbox->setText(info);
        return;
    }

    //No duplicates, just change info
    if(!controller.getStarManager()->changeStar(ui->le_name->text().trimmed(), column, values)) {
        ui->te_errorbox->setText("Failed to change star by Name");
    } else {
        QList<Star*> stars = controller.getStarManager()->getStars();
        emit renderChange(stars);
        ui->te_errorbox->setText("Successfully changed Star by name");
    }
}

void StarManagement::onRemoveStarClicked() {
    //Remove by ID if that setting is filled in
    if(!ui->le_ID->text().trimmed().isEmpty()) {
        if(!controller.getStarManager()->removeStar(ui->le_ID->text().toULongLong())) {
            ui->te_errorbox->setText("Failed to remove star by ID");
            return;
        }
        ui->te_errorbox->setText("Successfully removed star by ID");
        QList<Star*> stars = controller.getStarManager()->getStars();
        emit renderChange(stars);
        int starID = ui->le_ID->text().toULongLong();
        emit deleteFavorites(starID);
        return;
    }

    //Remove the star based on the name, it has to be exact name
    QString name = ui->le_name->text();
    //Find if there are duplicates and if they need to be handled
    QList<Star*> dupes = controller.getStarManager()->getDupliceStars(name);

    if(!dupes.isEmpty()) {
        //Handle duplicates by writing info about them in the errorbox using the pointers to get information
        //ID, Name, and distance most important I would guess
        QString info = "";
        for(int i = 0; i < dupes.size(); i++) {
            info += "Starname: " + dupes.at(i)->getName() + "\n";
            info += "ID: " + QString::number(dupes.at(i)->getId()) + "\n";
            info += "Distance: " + QString::number(dupes.at(i)->getPosition()->getDistance()) + "\n\n";
        }
        info += "Remove desired star by ID";
        ui->te_errorbox->setText(info);
        return;
    }

    //Ta fram ID:et till stjärnan vi tar bort så vi har den om vi lyckas ta bort stjärnan
    //Vi kommer inte kunna hitta den efter den är borta
    //Vi hårdkodar index 0 då vi vet att search bara kommer hitta en stjärna då tidigare kod hanterar duplicates
    Star* star = controller.getStarManager()->search(name)[0];
    int starID =controller.getStarManager()->getById().key(star);
    //No duplicates, just remove it
    if(!controller.getStarManager()->removeStar(name)) {
        ui->te_errorbox->setText("Failed to remove star by name");
    } else {
        ui->te_errorbox->setText("Successfully removed star by name");
        QList<Star*> stars = controller.getStarManager()->getStars();
        emit deleteFavorites(starID);
        emit renderChange(stars);
    }
}
