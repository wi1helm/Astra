#ifndef ENTRY_H
#define ENTRY_H

#include <QString>
#include <QSet>
#include <QMap>

class DataEntry
{
public:
    DataEntry() = default;

    void add(const QString& key, const QString& value);
    void merge(const DataEntry& other);

    bool has(const QString& key) const;
    QString value(const QString& key) const;
    const QSet<QString>& values(const QString& key) const;
    const QMap<QString, QSet<QString>>& properties() const;

    QString id() const;
    void clear(const QString& key);
private:
    QMap<QString, QSet<QString>> properties_;
};

#endif // ENTRY_H
