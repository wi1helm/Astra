#include "dataentry.h"
#include "constants.h"

/**
 * @brief add a property with value to the dataentry.
 * This represents a column in a csv file.
 * Howver is not orderd so diffrent entries could in reality not have the same properties
 *
 * @author Wilhelm Lidblad Jerrestål
 */

void DataEntry::add(const QString& key, const QString& value)
{
    properties_[key].insert(value);
}


/**
 * @brief Merge two entries, its properties and values
 *
 * @author Wilhelm Lidblad Jerrestål
 */

void DataEntry::merge(const DataEntry& other)
{
    for (auto it = other.properties_.cbegin(); it != other.properties_.cend(); ++it)
        for (const QString& val : it.value())
            properties_[it.key()].insert(val);
}

/**
 * @return returns true if the entry has a property, false otherwise, (ex "name")
 *
 * @author Wilhelm Lidblad Jerrestål
 */

bool DataEntry::has(const QString& key) const
{
    return properties_.contains(key);
}


/**
 * @return returns the first value for a property.
 * The reason its the first is we only care about the first value and its basiclly only name who has aliases but this is not cared about in database.
 *
 * @author Wilhelm Lidblad Jerrestål
 */

QString DataEntry::value(const QString& key) const
{
    if (!properties_.contains(key)) return {};
    if (properties_[key].isEmpty()) return {};
    return *properties_[key].cbegin();
}

/**
 * @return returns all properties and values for this entry. Bacisly the complte entry.
 *
 * @author Wilhelm Lidblad Jerrestål
 */
const QMap<QString, QSet<QString>>& DataEntry::properties() const
{
    return properties_;
}

/**
 * @return the id of the entry. Standard property key is "id" this is used to crossrefrence data from multiple files.
 *
 * @author Wilhelm Lidblad Jerrestål
 */
QString DataEntry::id() const
{
    return value(Stars::Col::GaiaID);
}

/**
 * @brief clear all values for a specific key. Used when modifying(espetialy cleaning  names)
 *
 * @author Wilhelm Lidblad Jerrestål
 */
void DataEntry::clear(const QString& key)
{
    properties_.remove(key);
}
