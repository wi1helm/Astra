#ifndef READER_H
#define READER_H

#include <QString>
#include <QVector>
#include "../dataset/dataset.h"

class Reader
{
public:
    Reader(const QString& path,
           const QVector<QString>& columns,
           const QString& separator = ",");

    DataSet read() const;

private:
    QString path;
    QVector<QString> columns;
    QString separator;
};

#endif // READER_H
