#ifndef DATABUILDER_H
#define DATABUILDER_H

#include "dataset.h"
#include "../reader/reader.h"
#include <QString>
#include <QVector>

/**
 * @brief Handles all dataset transformations and building logic.
 *
 * This class is responsible for:
 * - Reading data
 * - Merging datasets
 * - Performing calculations
 * - Filtering and formatting
 *
 * It acts as a reusable dataset builder.
 *
 * @author Wilhelm
 */
class DataBuilder
{
public:
    DataBuilder() = default;

    DataBuilder& read(const Reader& reader);

    /**
 * @brief calucaltes properties.
 * @param the output property name of the property calculated.
 * @author Wilhelm
 */
    DataBuilder& calcDistance(const QString& out);
    DataBuilder& calcMagnitude(const QString& out);
    DataBuilder& calcTemperature(const QString& out);
    DataBuilder& calcLuminosity(const QString& out);
    DataBuilder& calcRadiusAndDiameter(const QString& out1, const QString& out2);
    DataBuilder& calcMass(const QString& out);
    DataBuilder& calcColor(const QString& out);
    DataBuilder& calcSpectralClass(const QString& out);
    DataBuilder& filter(const QVector<QString>& required);
    DataBuilder& limit(int n);
    DataBuilder& cleanNames();

    DataBuilder& write(const QString& path,
                       const QVector<QString>& columns = {},
                       const QString& separator = "|");

    DataSet build() const;

private:
    DataSet dataset;
};

#endif // DATABUILDER_H
