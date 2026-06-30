#ifndef STARMANAGER_H
#define STARMANAGER_H

#include "data/dataset/idatagenerator.h"
#include "data/database/idatabase.h"
#include <QObject>
#include <QColor>
#include "objects/star.h"

/**
 * @brief StarManager manages stars and caches them for modifications.
 *
 * @author Andreas Claesson & Wilhelm Lidblad Jerrestål
 */


class StarManager : public QObject
{
    Q_OBJECT

public:
    StarManager(IDataBase* database, IDataGenerator* datagenerator, QObject* parent = nullptr);
    ~StarManager();

    /**
     * @brief addStarToDB adds a star to the database
     * @param name is the name of the star
     * @param diameter is the diameter of the star
     * @param ra
     * @param dec
     * @param distance is the distance in lightyears to the star
     * @param mass is the mass of the star in kg
     * @param Spectralclass is the spectralclass of the star
     * @param color is the color of the star
     * @param luminosity is the Luminocity of the star
     * @return returns true if it was successfully added and false otherwise
     * @author Andreas Claesson & someone I think
     */
    bool addStarToDB(QString name = "default", double diameter = 0, double ra = 0, double dec = 0, double distance = 0, double mass = 0, QString Spectralclass = "G", QColor color = QColor("red"), double luminosity = 0);
    /**
     * @brief addStar adds the star to the database as well as to the object pool
     * @param name is the name of the star
     * @param diameter is the diameter of the star
     * @param ra
     * @param dec
     * @param distance is the distance in lightyears to the star
     * @param mass is the mass of the star in kg
     * @param Spectralclass is the spectralclass of the star
     * @param color is the color of the star
     * @return returns true if it was successfully added and false otherwise
     * @author Andreas Claesson
     */
    bool addStar(QString name = "default", double diameter = 0, double ra = 0, double dec = 0, double distance = 0, double mass = 0, QString Spectralclass = "G", QColor color = QColor("red"), double luminocity = 0);
    /**
     * @brief removeStar Removes a star from the database using it's name
     * @param name The exact name of the star
     * @return Returns true if it successfully deleted it from the database
     * @author Andreas Claesson
     */
    bool removeStar(const QString& name);
    /**
     * @brief removeStar Removes a star from the database using it's id
     * @param id is the ID of the star in the database
     * @return Returns true if it was successfully removed and false otherwise
     * @author Andreas Claesson
     */
    bool removeStar(unsigned long long int id);
    /**
     * @brief changeStar Changes the information about the star in the database
     * @param name The name of the star that will be changed
     * @param column is a vector setting which columns to be changed
     * @param values are the values that will be set into those columns
     * @details It automatically fails if the Column and Values vectors aren't the same size. It also manages the changes to the starobject
     * @return Returns true if the change was a success
     * @author Andreas Claesson
     */
    bool changeStar(const QString& name, const QVector<QString>& column, const QVector<QString>& values);
    /**
     * @brief changeStar Changes the information about the star in the database
     * @param id ID is the id of the star that is to be changed
     * @param column is a vector setting which columns to be changed
     * @param values are the values that will be set into those columns
     * @details It automatically fails if the Column and Values vectors aren't the same size. It also manages the changes to the starobject
     * @return Returns true if the change was a success
     * @author Andreas Claesson
     */
    bool changeStar(unsigned long long int id, const QVector<QString>& column, const QVector<QString>& values);

    QVector<Star*> getFromDB();
    QVector<Star*> getFromDataset(DataSet& dataset);

    bool setup();
    void init();
    void clear();
    void load(const QVector<Star*>& stars);
    void fillDatabaseFromDataset(DataSet& dataset);

    /**
     * @brief search Searches for stars in the database to get them all
     * @param starname The name of the star that is being searhed for, or part of it
     * @param whatfilter A vector of the type of filters to be used
     * @param filters The actual values to filter by, more in details
     * @return Returns a QList of star pointers
     * @details whatfilter is supposed to be filled in with the constants for the database table columns for the star table
     * filters is filled with 2 items for each item in whatfilter, and search will ignore filters if that is not the case.
     * If a filter is a bound, with values, it'll need to be used with the lower and then upp bound
     * Example:
     * whatfilter = {Stars::Col::Diameter}, filters = {"300", "500"}
     * For things that search by name, or where there is not an upper or lower bound, use of the keyword "static" will change the behavior of the filter applied
     * Example:
     * whatfilter = {Stars::Col::SpectralClass}, filters = {"static", "G"}
     * @author Andreas Claesson & Wilhelm
     */
    QList<Star*> search(const QString &starname, const QVector<QString>& whatfilter = {}, const QVector<QString>& filters = {});

    QList<Star*> getStars() const;
    QHash<int, Star*> getById() const;
    /**
     * @brief getDupliceStars gets a list of duplciate stars
     * @param name The name of the stars that may be duplicated
     * @return Returns a list of stars, if it is empty, no duplicates
     * @author Andreas Claesson
     */
    QList<Star*> getDupliceStars(const QString& name);
    Star* getSun() const;
    Star* getSelected() const;
    void setSelected(Star* star);

private:
    // Added this to not have issue with openInfo(star)
    Star* selected = nullptr;

    IDataBase* database;
    IDataGenerator* datagenerator;

    /**
    * @brief A cache to hold database id -> star object
    *
    * @author Wilhelm Lidblad Jerrestål
    */
    QHash<int, Star*> byId;
    /**
     * @brief addStarObject adds a star object to the ID has after creating one
     * @param name is the name of the star
     * @param id is the id of the star
     * @details The data for the star is gotten via the database. Both name and id can be used however id will have priority
     * @return Returns true if it successfully added and false otherwise
     * @author Andreas Claesson
     */
    bool addStarObject(const QString& name = "", unsigned long long int id = 0);
    /**
     * @brief changeStarObject changes the data of a starobject depending on the data in the database
     * @param name is the name of the star
     * @param id is the id of the star
     * @details The data is gotten via the database. Id is primarely used to find the star, however name is used when id = 0
     * @return Returns true if it is a success and false otherwise
     * @author Andreas Claesson
     */
    bool changeStarObject(const QString& name = "", unsigned long long int id = 0);
    /**
     * @brief removeStarObject Removes the object from the QHash
     * @param name is the name of the star
     * @param id is the id of the star
     * @details ID is used primarely, and is unused if it is 0, then name is used.
     * NOTE: this function does NOT handle duplicates, so if the name is used it cannot have duplicates or only the first one will be changed, id is used instead there
     * @return Returns true if the starobject was removed from the hash
     */
    bool removeStarObject(const QString& name = "", unsigned long long int id = 0);
signals:
    void render();
    void setLoadingText(QString msg);
};

#endif // STARMANAGER_H
