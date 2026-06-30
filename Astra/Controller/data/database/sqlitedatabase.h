#ifndef SQLITEDATABASE_H
#define SQLITEDATABASE_H

#include "idatabase.h"

#include <QString>
#include <QtSql/QSqlDatabase>
#include <QtSql/QSqlQuery>

class SQLiteDataBase : public IDataBase
{
public:
    SQLiteDataBase();
    ~SQLiteDataBase() override;

    // Connection handling
    bool open(const QString& dbName) override;
    void close() override;
    bool isOpen() const override;

    // Query execution
    bool execute(const QString& query) override;
    bool insertRow(const QString& table, const QVariantMap& values) override;
    // Data retrieval
    QVector<QVector<QString>> getTable(const QString& table, const QVector<QString>& fields) override;
    QVector<QVector<QString>> searchTable(const QString table, const QVector<QString> &fields, const QString &spec) override;

    unsigned long int getTableSize(const QString& tablename) override;
    QVector<QVector<QString>> getDuplicates(const QString &table, const QVector<QString>& returnfields, const QString &field, const QString &data) override;

private:
    QSqlDatabase db;
};

#endif // SQLITEDATABASE_H
