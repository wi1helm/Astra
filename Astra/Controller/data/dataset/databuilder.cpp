#include "databuilder.h"
#include <cmath>
#include <QFile>
#include <QFileInfo>
#include <QDir>
#include <QDebug>
#include <QTextStream>
#include <QColor>

/**
 * @brief Reads data from a Reader and merges it into the dataset.
 *
 * Each read operation loads a dataset and merges it with the existing one.
 *
 * @author Wilhelm Lidblad Jerrestål
 */
DataBuilder& DataBuilder::read(const Reader& reader)
{
    DataSet result = reader.read();

    qDebug() << "Read" << result.size() << "entries from reader";

    dataset.merge(result);

    qDebug() << "Dataset now has" << dataset.size() << "entries";

    return *this;
}

/**
 * @brief Calculates distance from parallax.
 *
 * Formula:
 * distance = 1000 * 3.26156 / parallax
 *
 * @author Wilhelm Lidblad Jerrestål
 */
DataBuilder& DataBuilder::calcDistance(const QString& out)
{
    for (DataEntry& entry : dataset.entries())
    {
        if (entry.has("distance")) continue;
        if (!entry.has("parallax")) continue;

        double parallax = entry.value("parallax").toDouble();
        if (parallax <= 0) continue;

        double distance = 1000.0 * 3.26156 / parallax;
        entry.add(out, QString::number(distance));
    }

    return *this;
}

/**
 * @brief Calculates magnitude from available photometric data.
 *
 * @author Wilhelm Lidblad Jerrestål
 */
DataBuilder& DataBuilder::calcMagnitude(const QString& out)
{
    for (DataEntry& entry : dataset.entries())
    {
        if (entry.has("magnitude")) continue;

        if (entry.has("mag_v"))
        {
            entry.add("magnitude", entry.value("mag_v"));
        }
        else if (entry.has("mag_g") && entry.has("bp") && entry.has("rp"))
        {
            double g  = entry.value("mag_g").toDouble();
            double bp = entry.value("bp").toDouble();
            double rp = entry.value("rp").toDouble();

            double ci = bp - rp;
            double mag = g + 0.0176 + 0.00686 * ci + 0.1732 * ci * ci;

            entry.add(out, QString::number(mag));
        }

    }

    return *this;
}

/**
 * @brief Estimates temperature using color index or spectral class.
 *
 * @author Wilhelm Lidblad Jerrestål
 */
DataBuilder& DataBuilder::calcTemperature(const QString& out)
{
    for (DataEntry& entry : dataset.entries())
    {
        if (entry.has("temperature")) continue;

        double temp = 0;

        if (entry.has("bp") && entry.has("rp"))
        {
            double bp = entry.value("bp").toDouble();
            double rp = entry.value("rp").toDouble();
            double ci = bp - rp;

            temp = 4600.0 * (
                       1.0 / (0.92 * ci + 1.7) +
                       1.0 / (0.92 * ci + 0.62)
                       );
        }
        else if (entry.has("spectral_class"))
        {
            static const QMap<QChar, double> baseTemps = {
                {'O', 40000}, {'B', 20000}, {'A', 8500},
                {'F', 6500}, {'G', 5800}, {'K', 4500}, {'M', 3200}
            };

            QChar cls = entry.value("spectral_class")[0].toUpper();

            if (baseTemps.contains(cls))
                temp = baseTemps[cls];
        }

        if (temp > 0)
            entry.add(out, QString::number(temp));
    }

    return *this;
}

/**
 * @brief Calculates luminosity and solar luminosity ratio.
 *
 * @author Wilhelm Lidblad Jerrestål
 */
DataBuilder& DataBuilder::calcLuminosity(const QString& out)
{
    constexpr double baseLuminosity  = 3.0128e28;
    constexpr double solarLuminosity = 3.83e26;

    for (DataEntry& entry : dataset.entries())
    {
        if (entry.has("luminosity")) continue;
        if (!entry.has("magnitude") || !entry.has("distance")) continue;

        double mag  = entry.value("magnitude").toDouble();
        double dist = entry.value("distance").toDouble();

        double absMag = mag - 5.0 * std::log10(dist / 10.0);
        double luminosity = std::pow(10.0, absMag / -2.512) * baseLuminosity;

        entry.add(out, QString::number(luminosity));
    }

    return *this;
}

/**
 * @brief Calculates radius and diameter from luminosity and temperature.
 *
 * @author Wilhelm Lidblad Jerrestål
 */
DataBuilder& DataBuilder::calcRadiusAndDiameter(const QString& out1, const QString& out2)
{
    for (DataEntry& entry : dataset.entries())
    {
        if (entry.has("radius")) continue;
        if (!entry.has("luminosity") || !entry.has("temperature")) continue;

        double lum  = entry.value("luminosity").toDouble();
        double temp = entry.value("temperature").toDouble();

        double radius = std::sqrt(lum/(4*3.141*5.67*std::pow(10,-8)*std::pow(temp,4)));// * std::pow(5772.0 / temp, 2.0);

        entry.add(out1, QString::number(radius));
        entry.add(out2, QString::number(radius*2));
    }

    return *this;
}

/**
 * @brief Estimates stellar mass using luminosity relation.
 *
 * @author Wilhelm Lidblad Jerrestål
 */
DataBuilder& DataBuilder::calcMass(const QString& out)
{
    constexpr double solarLuminosity = 3.83e26;
    constexpr double solarMass = 1.9891e30;

    for (DataEntry& entry : dataset.entries())
    {
        if (entry.has("mass")) continue;
        if (!entry.has("luminosity")) continue;

        double lum = entry.value("luminosity").toDouble();

        double mass =
            std::pow((lum / solarLuminosity) * 1.4, 1.0 / 3.5) *
            solarMass;

        entry.add(out, QString::number(mass));
    }

    return *this;
}

/**
 * @brief Assigns RGB color based on stellar temperature.
 *
 * @author Wilhelm Lidblad Jerrestål
 */
DataBuilder& DataBuilder::calcColor(const QString& out)
{
    for (DataEntry& entry : dataset.entries())
    {
        if (entry.has("color")) continue;
        if (!entry.has("temperature")) continue;

        double temp = entry.value("temperature").toDouble() / 100.0;

        double r, g, b;

        if (temp <= 66.0)
            r = 255;
        else
        {
            r = temp - 60.0;
            r = 329.698727446 * std::pow(r, -0.1332047592);
            r = std::clamp(r, 0.0, 255.0);
        }

        if (temp <= 66.0)
        {
            g = temp;
            g = 99.4708025861 * std::log(g) - 161.1195681661;
        }
        else
        {
            g = temp - 60.0;
            g = 288.1221695283 * std::pow(g, -0.0755148492);
        }

        g = std::clamp(g, 0.0, 255.0);

        if (temp >= 66.0)
            b = 255;
        else if (temp <= 19.0)
            b = 0;
        else
        {
            b = temp - 10.0;
            b = 138.5177312231 * std::log(b) - 305.0447927307;
            b = std::clamp(b, 0.0, 255.0);
        }

        QString hex = QString("#%1%2%3")
                          .arg(static_cast<int>(r), 2, 16, QChar('0'))
                          .arg(static_cast<int>(g), 2, 16, QChar('0'))
                          .arg(static_cast<int>(b), 2, 16, QChar('0'));

        entry.add(out, hex);
    }

    return *this;
}

/**
 * @brief Assigns spectral class from temperature.
 *
 * @author Wilhelm Lidblad Jerrestål
 */
DataBuilder& DataBuilder::calcSpectralClass(const QString& out)
{
    for (DataEntry& entry : dataset.entries())
    {
        if (entry.has("spectral_class")) continue;
        if (!entry.has("temperature")) continue;

        double temp = entry.value("temperature").toDouble();
        QString cls;

        if      (temp >= 30000) cls = "O";
        else if (temp >= 10000) cls = "B";
        else if (temp >= 7500)  cls = "A";
        else if (temp >= 6000)  cls = "F";
        else if (temp >= 5200)  cls = "G";
        else if (temp >= 3700)  cls = "K";
        else                    cls = "M";

        entry.add(out, cls);
    }

    return *this;
}

/**
 * @brief Filters dataset by required properties.
 *
 * @author Wilhelm Lidblad Jerrestål
 */
DataBuilder& DataBuilder::filter(const QVector<QString>& required)
{
    auto& entries = dataset.entries();

    auto it = entries.begin();
    while (it != entries.end())
    {
        bool keep = true;

        for (const QString& prop : required)
        {
            if (!it->has(prop))
            {
                keep = false;
                break;
            }
        }

        it = keep ? ++it : entries.erase(it);
    }

    return *this;
}

/**
 * @brief Limits dataset to N entries.
 *
 * @author Wilhelm Lidblad Jerrestål
 */
DataBuilder& DataBuilder::limit(int n)
{
    auto& entries = dataset.entries();

    while (entries.size() > n)
        entries.erase(--entries.end());

    return *this;
}

/**
 * @brief Cleans star names by removing catalog prefix.
 *
 * @author Wilhelm Lidblad Jerrestål
 */
DataBuilder& DataBuilder::cleanNames()
{
    for (DataEntry& entry : dataset.entries())
    {
        if (!entry.has("name")) continue;

        QString name = entry.value("name");
        int space = name.indexOf(' ');

        if (space != -1)
            name = name.mid(space + 1).trimmed();

        entry.clear("name");
        entry.add("name", name);
    }

    return *this;
}

/**
 * @brief Writes dataset to file for debugging/export.
 *
 * @author Wilhelm Lidblad Jerrestål
 */
DataBuilder& DataBuilder::write(const QString& path,
                                const QVector<QString>& columns,
                                const QString& separator)
{
    QFileInfo info(path);
    QDir dir = info.dir();

    if (!dir.exists())
        dir.mkpath(".");

    QFile file(path);

    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        qDebug() << "Failed to open file:" << path;
        return *this;
    }

    QTextStream out(&file);

    for (const DataEntry& entry : dataset.entries())
    {
        QStringList parts;

        if (columns.isEmpty())
        {
            for (auto it = entry.properties().cbegin();
                 it != entry.properties().cend(); ++it)
            {
                QString vals = it.value().values().join(",");
                parts << it.key() + "=" + vals;
            }
        }
        else
        {
            for (const QString& col : columns)
            {
                parts << (entry.has(col) ? entry.value(col) : "");
            }
        }

        out << parts.join(separator) << "\n";
    }

    file.close();
    return *this;
}

/**
 * @brief Returns final built dataset.
 *
 * @author Wilhelm Lidblad Jerrestål
 */
DataSet DataBuilder::build() const
{
    return dataset;
}
