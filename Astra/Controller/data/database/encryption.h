#ifndef ENCRYPTION_H
#define ENCRYPTION_H

#include <QtCore>
#include <QCryptographicHash>
#include <random>

namespace {
/**
 * @brief randomnumgen Generates a random number between 33 and 125
 * @return Returns the number in a char type
 */
inline char randomnumgen() {
    //generate rng
    static std::mt19937 gen(std::random_device{}());
    //range definition
    std::uniform_int_distribution<> range(33, 125);
    //generate number
    return static_cast<char>(range(gen));
}

}

namespace cryptic {
/**
 * @brief hashpassword Hashes a password using a hashing algorithm
 * @param password The password itself in plaintext
 * @param salt The salt that will be applied to the password
 * @param gensalt Wether to generate a random salt or use the one that was passed
 * @return Returns a string of the password after it's been hashed
 * @author Andreas Claesson
 */
QString hashpassword(QString password, QString salt = "");

/**
 * @brief saltgenerator generates a random salt to salt passwords with
 * @return Returns the salt as a string
 * @author Andreas Claesson
 */
QString saltgenerator();
}

#endif // ENCRYPTION_H
