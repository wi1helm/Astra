#include "dataset.h"

/**
 * @brief adds an entry to a dataset, entry basicly means a row in a file or a star
 *
 * @author Wilhelm Lidblad Jerrestål
 */

void DataSet::add(const DataEntry& entry)
{
    QString key = entry.id();
    if (key.isEmpty()) return;

    if (entries_.contains(key))
        entries_[key].merge(entry);
    else
        entries_[key] = entry;
}


/**
 * @brief Merge two datasets. This is done when two files contain diffrent information for same star or if you have complete datasets you want to combine.
 *
 * @author Wilhelm Lidblad Jerrestål
 */

void DataSet::merge(const DataSet& other)
{
    for (const DataEntry& entry : other.entries_)
        add(entry);
}


/**
 * @return returns all entries in the dataset. The Key in this map is the id (normaly gaia id)
 *
 * @author Wilhelm Lidblad Jerrestål
 */

QMap<QString, DataEntry>& DataSet::entries()
{
    return entries_;
}


/**
 * @return the size or amount of entries in the dataset
 *
 * @author Wilhelm Lidblad Jerrestål
 */
int DataSet::size() const
{
    return entries_.size();
}
