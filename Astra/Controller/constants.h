#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <QString>

namespace Universe {


    // How many scene units represent 1 light-year
    // (used for rendering / scaling distance)
    constexpr double GALAXY_UNITS_PER_LIGHTYEAR = 500.0;

    // Real-world constant
    constexpr double LIGHTYEAR_IN_METERS = 9.461e15;

    constexpr double STAR_RADIUS_REFERENCE_RADIUS = 50.0;

    // Visual scaling (rendering)
    // Star size limits in scene units
    constexpr double STAR_RADIUS_MAX = 10000.0;
    constexpr double STAR_RADIUS_MIN = 10;

    constexpr double QUICK_DEFAULT_SPHERE_RADIUS = 50;
}

namespace Stars {

    namespace Units {
        constexpr double SOLAR_RADIUS      = 6.957e8;   // meters
        constexpr double SOLAR_MASS        = 1.9891e30;  // kg
        constexpr double SOLAR_LUMINOSITY  = 3.828e26;   // watts
    }

    namespace Orbit {
        constexpr double STANDARD_ORBIT_FROM_STAR = 300;
        constexpr double ORBIT_PADDING_MULTIPLE = 2.5;
        constexpr double DEFAULT_MIN_ZOOM         = 500.0;
        constexpr double MAX_ZOOM_OFFSET          = 8000.0;
    }


    namespace Table {
        inline const QString Star = QStringLiteral("Star");
    }

    namespace Col {
        inline const QString ID = QStringLiteral("id");
        inline const QString Name = QStringLiteral("name");
        inline const QString Diameter = QStringLiteral("diameter");
        inline const QString Color = QStringLiteral("color");
        inline const QString Ra = QStringLiteral("ra");
        inline const QString Dec = QStringLiteral("dec");
        inline const QString SpectralClass = QStringLiteral("spectral_class");
        inline const QString Distance = QStringLiteral("distance");
        inline const QString Mass = QStringLiteral("mass");

        inline const QString GaiaID = QStringLiteral("gaia_id");
        inline const QString Parallax = QStringLiteral("parallax");

        inline const QString MagV = QStringLiteral("mag_v");
        inline const QString MagG = QStringLiteral("mag_g");

        inline const QString Bp = QStringLiteral("bp");
        inline const QString Rp = QStringLiteral("rp");

        inline const QString Magnitude = QStringLiteral("magnitude");
        inline const QString Temperature = QStringLiteral("temperature");
        inline const QString Luminosity = QStringLiteral("luminosity");
        inline const QString Radius = QStringLiteral("radius");

    }
}
namespace Accounts {

    namespace Admin {
        inline const QString Username = QStringLiteral("Admin");
        inline const QString Password = QStringLiteral("12345");
    }

    namespace Table {
        inline const QString Roles     = QStringLiteral("Roles");
        inline const QString Account   = QStringLiteral("Account");
        inline const QString Favourite = QStringLiteral("Favourite");
    }
    namespace Col {
        inline const QString ID       = QStringLiteral("id");
        inline const QString Username = QStringLiteral("username");
        inline const QString Password = QStringLiteral("password");
        inline const QString Role     = QStringLiteral("role");
        inline const QString Salt     = QStringLiteral("salt");
        inline const QString UserID   = QStringLiteral("u_id");
        inline const QString StarID   = QStringLiteral("s_id");
    }
    namespace Role {
        inline const QString Admin = QStringLiteral("Admin");
        inline const QString User  = QStringLiteral("User");
    }
}

#endif // CONSTANTS_H
