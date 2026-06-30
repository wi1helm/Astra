#ifndef DATASET_H
#define DATASET_H

#include "dataentry.h"
#include <QMap>
#include <QString>

class DataSet
{
public:
    DataSet() = default;

    void add(const DataEntry& entry);
    void merge(const DataSet& other);

    QMap<QString, DataEntry>& entries();
    int size() const;

private:
    QMap<QString, DataEntry> entries_;
};

#endif // DATASET_H
