#include "sqlitedatabase.h"

SQLiteDataBase::SQLiteDataBase() {
    db = QSqlDatabase::addDatabase("QSQLITE");
    this->open("astra.db");
}

SQLiteDataBase::~SQLiteDataBase()
{
    close();
}

bool SQLiteDataBase::open(const QString& dbName) {
    db.setDatabaseName(dbName);
    return db.open();
}

void SQLiteDataBase::close() {
    if (db.isOpen())
        db.close();
}

bool SQLiteDataBase::isOpen() const {
    return db.isOpen();
}

bool SQLiteDataBase::execute(const QString& queryStr) {
    QSqlQuery query(db);
    return query.exec(queryStr);
}

bool SQLiteDataBase::insertRow(const QString& table, const QVariantMap& values)
{
    if (!db.isOpen() || values.isEmpty())
        return false;

    QStringList columns;
    QStringList placeholders;

    QSqlQuery query(db);

    for (auto it = values.constBegin(); it != values.constEnd(); ++it)
    {
        columns << it.key();
        placeholders << (":" + it.key());
    }

    QString sql = QString("INSERT INTO %1 (%2) VALUES (%3)")
                      .arg(table,
                           columns.join(", "),
                           placeholders.join(", "));

    query.prepare(sql);

    for (auto it = values.constBegin(); it != values.constEnd(); ++it)
    {
        query.bindValue(":" + it.key(), it.value());
    }

    return query.exec();
}

QVector<QVector<QString>> SQLiteDataBase::getTable(
    const QString& table,
    const QVector<QString>& fields)
{
    QVector<QVector<QString>> result;

    QString queryStr = "SELECT ";
    for (int i = 0; i < fields.size(); ++i) {
        if (i > 0) queryStr += ", ";
        queryStr += fields[i];
    }
    queryStr += " FROM " + table;

    QSqlQuery query(db);
    if (!query.exec(queryStr))
        return result;

    while (query.next()) {
        QVector<QString> row;
        for (int i = 0; i < fields.size(); ++i) {
            row.append(query.value(i).toString());
        }
        result.append(row);
    }

    return result;
}

QVector<QVector<QString>> SQLiteDataBase::searchTable(const QString table, const QVector<QString> &fields, const QString &spec)
{
    QVector<QVector<QString>> ret;

    QString query_string = "SELECT ";
    for (int i = 0; i < fields.size(); i++) {
        query_string += fields.at(i);
        if (i < fields.size() - 1)
            query_string += ", ";
    }
    query_string += " FROM " + table;
    query_string += " " + spec;

    qDebug() << "Query: " << query_string;

    QSqlQuery query(db);
    if (!query.exec(query_string))
        return ret;

    while (query.next()) {
        QVector<QString> row;
        for (int i = 0; i < fields.size(); i++) {
            row.append(query.value(i).toString());
        }
        ret.append(row);
    }

    return ret;
}

unsigned long int SQLiteDataBase::getTableSize(const QString& tablename) {
    QSqlQuery query(db);

    if (!query.exec(QString("SELECT COUNT(*) FROM %1").arg(tablename)))
        return 0;

    if (!query.next())
        return 0;

    return static_cast<unsigned long int>(query.value(0).toULongLong());
}

QVector<QVector<QString>> SQLiteDataBase::getDuplicates(const QString &table,
                                                        const QVector<QString>& returnfields,
                                                        const QString &field,
                                                        const QString &data) {
    QSqlQuery query(db);
    //Construct query to find which are duplicates, and send all info to caller
    QString sqlquery = QString("SELECT ");
    for(unsigned long int i = 0; i < returnfields.size(); i++) {
        sqlquery += returnfields.at(i);
        if(i != returnfields.size()-1) {
            sqlquery += ", ";
        }
    }
    sqlquery += " FROM " + table +
                " WHERE " + field + " IN (" +
                "SELECT " + field + " FROM " +
                table + " GROUP BY " + field +
                " HAVING COUNT(*) > 1)" +
                " AND " + field + " = " + data;

    qDebug() << "Query: " << sqlquery;

    if(!query.exec(sqlquery)) {
        qDebug() << "Failed to execute duplicate query";
        return QVector<QVector<QString>>{}; //Empty vector
    }
    if(!query.next()) {
        qDebug() << "Execution succeeded but there were no duplicates";
        return QVector<QVector<QString>>{QVector<QString>{}};
    }
    //Create the return vector and fill it with data
    QVector<QVector<QString>> ret;
    do {
        QVector<QString> temp;
        for(unsigned long int i = 0; i < returnfields.size(); i++) {
            temp.push_back(query.value(i).toString());
        }
        ret.push_back(temp);
    } while(query.next());

    qDebug() << "Duplicate size: " << ret.size();
    return ret;
}
