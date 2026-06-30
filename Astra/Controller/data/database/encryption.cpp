#include "encryption.h"

QString cryptic::saltgenerator() {
    //generate seed
    std::random_device seed;
    QString salt = "";
    //add a random amount of salt between 5-12 characters
    char len = randomnumgen() % 12;
    if(len < 5)
        len += 5;
    for(char i = 0; i < len; i++) {
        char temp = randomnumgen();
        //Don't use  single quotation marks as that breaks some code
        if(temp == 39)
            temp++;
        salt += temp;
    }
    qDebug() << "Salt: " << salt;
    return salt;
}

QString cryptic::hashpassword(QString password, QString salt) {
    //Add the password and salt string togheter
    password += salt;
    //qDebug() << "pass+salt: " << password;
    //Use hash algorithm on salted password
    QByteArray hash = password.toUtf8();
    hash = QCryptographicHash::hash(hash, QCryptographicHash::Sha256);
    //qDebug() << "After hash: " << hash.toHex();
    return QString(hash.toHex());
}
