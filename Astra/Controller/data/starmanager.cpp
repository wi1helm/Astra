#include "starmanager.h"
#include <QtConcurrent>
#include "position/equatorialposition.h"
#include "constants.h"
StarManager::StarManager(IDataBase* database, IDataGenerator* datagenerator, QObject* parent)
    : QObject(parent), database(database), datagenerator(datagenerator) {


}

StarManager::~StarManager()
{
    clear();
}

void StarManager::clear()
{
    for (Star* star : byId)
        delete star;

    byId.clear();
}

bool StarManager::setup()
{
    QString query = QString(
        "CREATE TABLE IF NOT EXISTS %1 ("
        "%2 INTEGER PRIMARY KEY, "
        "%3 TEXT, "
        "%4 REAL, "
        "%5 TEXT, "
        "%6 REAL, "
        "%7 REAL, "
        "%8 TEXT, "
        "%9 REAL, "
        "%10 REAL, "
        "%11 REAL)"
        )
        .arg(Stars::Table::Star)
        .arg(Stars::Col::ID)
        .arg(Stars::Col::Name)
        .arg(Stars::Col::Diameter)
        .arg(Stars::Col::Color)
        .arg(Stars::Col::Ra)
        .arg(Stars::Col::Dec)
        .arg(Stars::Col::SpectralClass)
        .arg(Stars::Col::Distance)
        .arg(Stars::Col::Mass)
        .arg(Stars::Col::Luminosity);

    return database->execute(query);
}

void StarManager::init()
{
    if (!this->setup()) {
        qDebug() << "StarManager failed: could not set up tables";
        return;
    }

    (void) QtConcurrent::run([this]() {
        QVector<Star*> stars;

        if (database->getTableSize(Stars::Table::Star) == 0) {
            emit setLoadingText("Generating Stars");
            DataSet dataset = datagenerator->generate();

            emit setLoadingText("Filling With Stars");
            stars = getFromDataset(dataset);
            fillDatabaseFromDataset(dataset);
        }
        else {
            emit setLoadingText("Getting The Stars");
            stars = getFromDB();
        }

        QMetaObject::invokeMethod(this, [this, stars]() {
            load(stars);
            emit render();
        }, Qt::QueuedConnection);
    });
}


QVector<Star*> StarManager::getFromDB()
{
    QVector<Star*> stars;
    auto table = database->getTable(Stars::Table::Star, {
        Stars::Col::ID,
        Stars::Col::Name,
        Stars::Col::Diameter,
        Stars::Col::Color,
        Stars::Col::Ra,
        Stars::Col::Dec,
        Stars::Col::SpectralClass,
        Stars::Col::Distance,
        Stars::Col::Mass,
        Stars::Col::Luminosity
    });

    for (const auto &row : table) {
        int id = row[0].toInt();
        QString name = row[1];
        double radius = row[2].toDouble() * 0.5;
        QColor color = QColor(row[3]);
        double ra = row[4].toDouble();
        double dec = row[5].toDouble();
        QString spectral = row[6];
        double distance = row[7].toDouble();
        double mass = row[8].toDouble();
        double luminosity = row[9].toDouble(); // New

        Position* pos = new EquatorialPosition(ra, dec, distance);

        Star* star = new Star(name, radius, color, pos, spectral, luminosity, mass, id);
        stars.append(star);
    }
    return stars;
}

QVector<Star*> StarManager::getFromDataset(DataSet& dataset)
{
    QVector<Star*> stars;

    int id = 1;

    for (const DataEntry& entry : dataset.entries())
    {
        QString name = entry.value(Stars::Col::Name);
        double radius = entry.value(Stars::Col::Diameter).toDouble() * 0.5;
        QColor color = QColor(entry.value(Stars::Col::Color));
        double ra = entry.value(Stars::Col::Ra).toDouble();
        double dec = entry.value(Stars::Col::Dec).toDouble();
        QString spectral = entry.value(Stars::Col::SpectralClass);
        double distance = entry.value(Stars::Col::Distance).toDouble();
        double mass = entry.value(Stars::Col::Mass).toDouble();
        double lum = entry.value(Stars::Col::Luminosity).toDouble();

        Position* pos = new EquatorialPosition(ra, dec, distance);
        Star* star = new Star(name, radius, color, pos, spectral, lum, mass, id);

        stars.append(star);
        ++id;
    }

    return stars;
}

void StarManager::load(const QVector<Star*>& stars)
{
    // tänk
    byId.clear();
    qDebug() << "loading stars:" << stars.size();
    for (Star* star : stars)
    {
        byId.insert(star->getId(), star);
    }
}

bool StarManager::addStarToDB(QString name, double diameter, double ra, double dec, double distance, double mass, QString spectralClass, QColor color, double luminocity) {
    //Create two different strings as that is easier to read and debug
    QString columns = QString("INSERT INTO %1 (%2, %3, %4, %5, %6, %7, %8, %9, %10) ")
                          .arg(Stars::Table::Star,
                               Stars::Col::Name,
                               Stars::Col::Diameter,
                               Stars::Col::Color,
                               Stars::Col::Ra,
                               Stars::Col::Dec,
                               Stars::Col::SpectralClass,
                               Stars::Col::Distance,
                               Stars::Col::Mass,
                               Stars::Col::Luminosity);
    QString values = QString("VALUES ('%1', '%2', '%3', '%4', '%5', '%6', '%7', '%8', '%9')")
                         .arg(name,
                              QString::number(diameter),
                              color.name(),
                              QString::number(ra),
                              QString::number(dec),
                              spectralClass,
                              QString::number(distance),
                              QString::number(mass),
                              QString::number(luminocity));

    //Connect them and send to database for execution
    QString query = columns + values;
    qDebug() << "Addstar query: " << query;

    return database->execute(query);
}

bool StarManager::addStar(QString name, double diameter, double ra, double dec, double distance, double mass, QString Spectralclass, QColor color, double luminocity) {
    //Add to datbase
    if(!addStarToDB(name, diameter, ra, dec, distance, mass, Spectralclass, color, luminocity)) {
        qDebug() << "Failed to add star to database";
        return false;
    }
    //Add to object pool
    if(!addStarObject(name)) {
        qDebug() << "Failed to add star to hash";
        return false;
    }
    return true;
}

bool StarManager::removeStar(const QString &name) {
    //The object needs to be removed first as that is dependent on the database
    if(!removeStarObject(name)) {
        qDebug() << "Failed to remove object from pool, will not be removed from database either";
        return false;
    }
    //Search the database and delete the row
    QString query = QString("DELETE FROM %1 WHERE %2 = '%3'").arg(Stars::Table::Star, Stars::Col::Name, name);
    if(!database->execute(query)) {
        qDebug() << "Failed to remove star from DB using name";
        return false;
    }
    return true;
}

bool StarManager::removeStar(unsigned long long id) {
    //The object needs to be removed first as that is dependent on the database
    if(!removeStarObject("", id)) {
        qDebug() << "Failed to remove object from pool, will not be removed from database either";
        return false;
    }
    //Search the database and delete the row
    QString query = QString("DELETE FROM %1 WHERE %2 = '%3'").arg(Stars::Table::Star, Stars::Col::ID, QString::number(id));
    if(!database->execute(query)) {
        qDebug() << "Failed to remove star from DB using id";
        return false;
    }
    return true;
}

bool StarManager::changeStar(const QString &name, const QVector<QString> &column, const QVector<QString> &values) {
    if(column.size() != values.size()) {
        qDebug() << "Columns and values aren't valid sizes for changing star";
        return false;
    }
    //Create start of change string
    QString start = QString("UPDATE %1 SET ").arg(Stars::Table::Star);
    //Create change string based on values
    for(qsizetype i = 0; i < column.size(); i++) {
        QString setter = QString("%1 = '%2'").arg(column.at(i), values.at(i));
        if(i < column.size()-1)
            setter += ", ";
        start += setter;
    }
    //Construct end clause
    QString end = QString(" WHERE %1 = '%2'").arg(Stars::Col::Name, name);

    if(!database->execute(start + end)) {
        qDebug() << "Failed to change by name";
        return false;
    }
    return changeStarObject(name);
}

bool StarManager::changeStar(unsigned long long id, const QVector<QString> &column, const QVector<QString> &values) {
    if(column.size() != values.size()) {
        qDebug() << "Columns and values aren't valid sizes for changing star";
        return false;
    }
    //Create start of change string
    QString start = QString("UPDATE %1 SET ").arg(Stars::Table::Star);
    //Create change string based on values
    for(qsizetype i = 0; i < column.size(); i++) {
        QString setter = QString("%1 = '%2'").arg(column.at(i), values.at(i));
        if(i < column.size()-1)
            setter += ", ";
        start += setter;
    }
    //Construct end clause
    QString end = QString(" WHERE %1 = '%2'").arg(Stars::Col::ID, QString::number(id));

    if(!database->execute(start + end)) {
        qDebug() << "Failed to change star";
        return false;
    }
    //Change the starobject by id
    return changeStarObject("", id);
}

void StarManager::fillDatabaseFromDataset(DataSet& dataset)
{
    qDebug() << "Filling database from dataset...";

    int count = 0;

    for (const DataEntry& entry : dataset.entries())
    {
        QVariantMap row;

        row[Stars::Col::Name] = entry.value(Stars::Col::Name);
        row[Stars::Col::Diameter] = entry.value(Stars::Col::Diameter).toDouble();
        row[Stars::Col::Color] = QColor(entry.value(Stars::Col::Color));
        row[Stars::Col::Ra] = entry.value(Stars::Col::Ra).toDouble();
        row[Stars::Col::Dec] = entry.value(Stars::Col::Dec).toDouble();
        row[Stars::Col::SpectralClass] = entry.value(Stars::Col::SpectralClass);
        row[Stars::Col::Distance] = entry.value(Stars::Col::Distance).toDouble();
        row[Stars::Col::Mass] = entry.value(Stars::Col::Mass).toDouble();
        row[Stars::Col::Luminosity] = entry.value(Stars::Col::Luminosity).toDouble();

        database->insertRow(Stars::Table::Star, row);

        count++;
    }

    qDebug() << "Successfully inserted" << count << "stars.";
}

QList<Star*> StarManager::search(const QString &starname, const QVector<QString>& whatfilter, const QVector<QString>& filters)
{
    QList<Star*> ret;

    //Create filter string using type and checking
    QString filter = "";
    //Reset filters if whatfilter and filters are not correct size (1:2 ratio)
    if(filters.size() == 2*whatfilter.size()) {
        //Correct size, do filters
        for(std::uint16_t i = 0; i < whatfilter.size(); i++) {
            //Check for static
            if(filters.at(2*i).trimmed() == QString("static").trimmed()) {
                //For the static pair we want to select the second box, hence 2i + 1
                filter += QString(" AND  %1 LIKE '%%2%'").arg(whatfilter.at(i), filters.at(2*i+1));
            } else {
            //Append lower and upper bound to filters, not strings and therefor valid and not needing single quatation string literals
            filter += QString(" AND  %1 >= %2 AND  %1 <= %3")
                          .arg(whatfilter.at(i), filters.at(2*i), filters.at(2*i+1));
            }
        }
    } else {
        qDebug() << "Filters not done correctly";
    }

    QVector<QVector<QString>> results = database->searchTable(
        Stars::Table::Star,
        { Stars::Col::ID },
        QString("WHERE %1 LIKE '%%2%'").arg(Stars::Col::Name, starname) + filter
        );

    for (const auto& row : results) {
        if (row.isEmpty()) continue;
        int id = row[0].toInt();
        if (byId.contains(id))
            ret.append(byId[id]);
    }

    return ret;
}

QList<Star*> StarManager::getDupliceStars(const QString &name) {
    QVector<QVector<QString>> dupes = database->getDuplicates(Stars::Table::Star, QVector<QString>{Stars::Col::ID}, Stars::Col::Name, "'"+name+"'");
    QList<Star*> ret;
    for(auto v1 : dupes) {
        for(auto v2 : v1) {
            ret.push_back(this->getById().value(v2.toULongLong()));
        }
    }
    qDebug() << "Duplicate size of starptr: " << ret.size();
    return ret;
}

bool StarManager::addStarObject(const QString& name, unsigned long long int id) {
    //Every database field needed, get them in order of star creation
    QVector<QString> fields = {Stars::Col::Name,
                               Stars::Col::Diameter,
                               Stars::Col::Color,
                               Stars::Col::Ra,
                               Stars::Col::Dec,
                               Stars::Col::Distance,
                               Stars::Col::SpectralClass,
                               Stars::Col::Luminosity,
                               Stars::Col::Mass,
                               Stars::Col::ID};
    //Find it by id if it doesn't equal 0
    QString specification;
    if(id != 0) {
        specification = QString("Where %1 = %2").arg(Stars::Col::ID).arg(id);
    } else {
        specification = QString("WHERE %1 = '%2'").arg(Stars::Col::Name, name);
    }

    QVector<QVector<QString>> data = database->searchTable(Stars::Table::Star, fields, specification);
    if(data.size() == 0) {
        qDebug() << "No data found, cannot add star object";
        return false;
    }
    for(qsizetype i = 0; i < data.size(); i++) {
        QVector<QString> info = data.at(i);

        QString _name = info.at(0);
        double radius = info.at(1).toDouble() / 2;
        QColor color = QColor(info.at(2));
        double ra = info.at(3).toDouble();
        double dec = info.at(4).toDouble();
        double distance = info.at(5).toDouble();
        QString spectral = info.at(6);
        double luminosity = info.at(7).toDouble();
        double mass = info.at(8).toDouble();
        unsigned long long int _id = info.at(9).toULongLong();


        //Create a new star and try to insert it
        Position* pos = new EquatorialPosition(ra, dec, distance);
        Star* star = new Star(_name, radius, color, pos, spectral, luminosity, mass, _id);
        if(!byId.tryInsert(_id, star).inserted) {
            qDebug() << "Failed to add star to addStarObject at inserting into hash, already exists as: " << star->getName();
            //If the star fails to insert, remove the pointer, as this will be a common memory leak for adding stars with the same name
            delete star;
        }
    }
    return true;
}

bool StarManager::changeStarObject(const QString &name, unsigned long long id) {
    //Get the starobject and change it based on database info
    //Every database field needed, get them in order to change object
    QVector<QString> fields = {Stars::Col::Name,
                               Stars::Col::Diameter,
                               Stars::Col::Color,
                               Stars::Col::Ra,
                               Stars::Col::Dec,
                               Stars::Col::Distance,
                               Stars::Col::SpectralClass,
                               Stars::Col::Luminosity,
                               Stars::Col::Mass,
                               Stars::Col::ID};
    //Find it by id if it doesn't equal 0
    QString specification;
    if(id != 0) {
        specification = QString("Where %1 = %2").arg(Stars::Col::ID).arg(id);
    } else {
        specification = QString("WHERE %1 = '%2'").arg(Stars::Col::Name, name);
    }
    QVector<QVector<QString>> data = database->searchTable(Stars::Table::Star, fields, specification);
    if(data.size() == 0) {
        qDebug() << "No data found, cannot add star object";
        return false;
    }
    QVector<QString> info = data.at(0);

    //Set all the info to use _variable is for things that already have a local scope
    QString _name = info.at(0);
    double radius = info.at(1).toDouble()/2;
    QColor color = QColor(info.at(2));
    double ra = info.at(3).toDouble();
    double dec = info.at(4).toDouble();
    double distance = info.at(5).toDouble();
    QString spectral = info.at(6);
    double luminosity = info.at(7).toDouble();
    double mass = info.at(8).toDouble();
    unsigned long long int _id = info.at(9).toULongLong();
    //change by id
    Star* changing;
    if(id != 0) {
        changing = getById().value(id, nullptr);
        if(!changing) {
            failed_star_pointer:
            qDebug() << "Failed to get starpointer";
            return false;
        }
    } else {
        //use _id from database
        changing = getById().value(_id, nullptr);
        if(!changing)
            goto failed_star_pointer;
    }
    //Change star information
    changing->setName(_name);
    changing->setRadius(radius);
    changing->setColor(color);
    EquatorialPosition* new_position = new EquatorialPosition(ra, dec, distance);
    changing->setPosition(new_position);
    //We update the render position here as well, this makes it possible for an admin to break the collision system until restart
    changing->setRenderPosition(nullptr);
    changing->setSpectralClass(spectral);
    changing->setLuminosity(luminosity);
    changing->setMass(mass);

    return true;
}

//Note: because of how this is called, it does not work with duplicates, as that is handled by the caller
bool StarManager::removeStarObject(const QString &name, unsigned long long id) {
    //Only ID needed to remove starobject from object pool
    QVector<QString> fields = {Stars::Col::ID};
    //Find it by id if it doesn't equal 0
    QString specification;
    if(id != 0) {
        specification = QString("Where %1 = %2").arg(Stars::Col::ID).arg(id);
    } else {
        specification = QString("WHERE %1 = '%2'").arg(Stars::Col::Name, name);
    }
    QVector<QVector<QString>> data = database->searchTable(Stars::Table::Star, fields, specification);
    if(data.size() == 0) {
        qDebug() << "No data found, cannot add star object";
        return false;
    }
    QVector<QString> info = data.at(0);
    unsigned long long int _id = info.at(0).toULongLong();
    //Get the star pointer and delete it before removing from hash
    Star* remove = byId.take(_id);
    //If remove is a nullptr (defaultvalue of take when pointer), return false, otherwise delete the pointer and return true
    if(!remove)
        return false;
    delete remove;
    return true;
}
// Wilhelm Lidblad jerrestål har gjort detta
Star* StarManager::getSun() const {
    Star* sun = nullptr;
    double minDist = std::numeric_limits<double>::max();

    for (Star* star : byId) {
        if (!star || !star->getPosition()) continue;
        double d = star->getPosition()->getDistance();
        if (d < minDist) {
            minDist = d;
            sun = star;
        }
    }
    return sun;
}


QList<Star*> StarManager::getStars() const { return byId.values(); }

QHash<int, Star*> StarManager::getById() const { return byId; }

Star* StarManager::getSelected() const { return this->selected; }

void StarManager::setSelected(Star* star) { this->selected = star; }

