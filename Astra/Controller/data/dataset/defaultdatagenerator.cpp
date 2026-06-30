#include "defaultdatagenerator.h"
#include "databuilder.h"
#include "constants.h"

/**
 * @brief Generates dataset using databuilder.
 */
DataSet DefaultDataGenerator::generate()
{
    return DataBuilder()

    // Input data sources
    .read(Reader(":/data/simbad.csv",
        {
            Stars::Col::Name,
            Stars::Col::GaiaID,
            Stars::Col::Parallax,
            Stars::Col::Ra,
            Stars::Col::Dec,
            Stars::Col::MagV,
            Stars::Col::MagG,
            Stars::Col::SpectralClass
        },
        "|"))

        .read(Reader(":/data/name.csv",
        {
            Stars::Col::GaiaID,
            Stars::Col::Name,
            Stars::Col::ID
        },
        "|"))

        .read(Reader(":/data/gaia.csv",
        {
            Stars::Col::GaiaID,
            Stars::Col::Bp,
            Stars::Col::Rp
        },
        ","))

        // Derived properties
        .calcDistance(Stars::Col::Distance)
        .calcMagnitude(Stars::Col::Magnitude)
        .calcTemperature(Stars::Col::Temperature)
        .calcLuminosity(Stars::Col::Luminosity)
        .calcRadiusAndDiameter(Stars::Col::Radius, Stars::Col::Diameter)
        .calcMass(Stars::Col::Mass)
        .calcColor(Stars::Col::Color)
        .calcSpectralClass(Stars::Col::SpectralClass)

        .cleanNames()

        // Merge sun data
        .read(Reader(":/data/sun.csv",
        {
            Stars::Col::GaiaID,
            Stars::Col::Name,
            Stars::Col::Diameter,
            Stars::Col::Color,
            Stars::Col::Ra,
            Stars::Col::Dec,
            Stars::Col::SpectralClass,
            Stars::Col::Distance,
            Stars::Col::Mass,
            Stars::Col::Luminosity
        },
        ","))
        .filter(
        {
            Stars::Col::Name,
            Stars::Col::Diameter,
            Stars::Col::Color,
            Stars::Col::Ra,
            Stars::Col::Dec,
            Stars::Col::SpectralClass,
            Stars::Col::Distance,
            Stars::Col::Mass,
            Stars::Col::Luminosity
        })
        .build();
}
