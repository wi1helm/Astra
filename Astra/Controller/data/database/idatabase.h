#ifndef IDATABASE_H
#define IDATABASE_H

#include <QString>
#include <QVector>

class IDataBase
{
public:
    virtual ~IDataBase() = default;

    // Connection handling
    virtual bool open(const QString& dbName) = 0;
    virtual void close() = 0;
    virtual bool isOpen() const = 0;

    // Query execution
    virtual bool execute(const QString& query) = 0;

    /**
     * @brief getTable Returns the data of every row from a table
     * @param tablename The name of the table
     * @param fields The fields in the database table within a vector using QStrings
     * @return std::vector<std::vector<<QString>> a vector of vectors made of strings corresponding to the fields specified in the second parameter (vector fields)
     * @details Example: [ID, username, password, role] Using size() on std::vector will show how many items are in each vector, and fields will already determine how many columns are returned in each
     */
    virtual QVector<QVector<QString>> getTable(const QString& table, const QVector<QString>& fields) = 0;
    virtual QVector<QVector<QString>> searchTable(const QString table, const QVector<QString> &fields, const QString &spec) = 0;
    /**
     * @brief getTableSize gives the size of a table in the database
     * @param tablename The name of the table
     * @return returns an unsigned integer with the size of the table
     * @details It will return 0 if the table is either empty or something went wrong
     */
    virtual unsigned long int getTableSize(const QString& tablename) = 0;
    virtual bool insertRow(const QString& table, const QVariantMap& values) = 0;
    /**
     * @brief getDuplicates finds duplicates in a table based on the data
     * @param table The table that has to be searched
     * @param returnfields is all the fields of data that are wanted
     * @param field Which field to check for duplicates in
     * @param data The specified data that will be duplicate checked
     * @details If data = "Kate" then it'll search the table for duplices where field = "Kate"
     * @return Returns a QVector with a Vector with the information, if it is empty, then it failed
     * @author Andreas Claesson
     */
    virtual QVector<QVector<QString>> getDuplicates(const QString& table, const QVector<QString>& returnfields, const QString& field, const QString& data) = 0;
};

#endif // IDATABASE_H
