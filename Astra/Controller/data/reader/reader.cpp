#include "reader.h"
#include <QFile>
#include <QTextStream>
#include <QDebug>

Reader::Reader(const QString& path,
               const QVector<QString>& columns,
               const QString& separator)
    : path(path), columns(columns), separator(separator)
{}



/**
 * @brief Reads a file and creates a dataset with the properties given in constructor.
 *
 * @return read dataset
 *
 * @author Wilhelm Lidblad Jerrestål
 */

DataSet Reader::read() const
{
    DataSet dataset;

    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "Failed to open file:" << path;  // ADD
        return dataset;
    }
    QTextStream in(&file);
    while (!in.atEnd())
    {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;
        QStringList parts = line.split(separator);
        DataEntry entry;

        for (int i = 0; i < columns.size() && i < parts.size(); ++i)
        {
            if (columns[i].isEmpty()) continue;
            QString val = parts[i].trimmed().remove('"');
            if (!val.isEmpty())
                entry.add(columns[i], val);
        }

        dataset.add(entry);
    }

    file.close();
    return dataset;
}
