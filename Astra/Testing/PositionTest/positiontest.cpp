#include <QtTest>
#include <QVector3D>
#include <cmath>

#include "position/cartesianposition.h"
#include "position/equatorialposition.h"

/**
 * @file positionintegrationtest.cpp
 * @brief Integration tests for CartesianPosition and EquatorialPosition.
 * @author: Wilhelm Lidblad Jerrestål
 */

class PositionIntegrationTest : public QObject
{
    Q_OBJECT

private slots:

    //Cartesian: verifies origin vector (0,0,0)
    void testCartesianVectorZero();

    //Cartesian: verifies distance calculation using 3-4-5 rule
    void testCartesianDistance();

    //Cartesian: verifies stored vector is returned correctly
    void testCartesianVector();

    //Equatorial: verifies that zero distance returns zero vector
    void testEquatorialToVectorZero();

    //Equatorial: verifies RA=0°, DEC=0° points along +X axis
    void testEquatorialToVectorSimple();

    //Equatorial: verifies mathematically derived cube-like output (1,1,1)
    void testEquatorialPerfectCube();

    //Edge case: North pole (DEC = +90°), RA becomes irrelevant
    void testEquatorialNorthPole();

    //Edge case: South pole (DEC = -90°)
    void testEquatorialSouthPole();

    //Edge case: RA wrapping (0° and 360° are equivalent)
    void testEquatorialRAWrap();

    //Verifies stored distance getter
    void testEquatorialDistance();

    //Invariant test: vector magnitude must equal input distance
    void testDistanceInvariant();

    //Edge case: negative distance is treated as absolute value
    void testNegativeDistanceGeneral();
};

void PositionIntegrationTest::testCartesianVectorZero()
{
    CartesianPosition pos(0, 0, 0);
    QVector3D vec = pos.toVector();

    QCOMPARE(vec.x(), 0.0f);
    QCOMPARE(vec.y(), 0.0f);
    QCOMPARE(vec.z(), 0.0f);
}

void PositionIntegrationTest::testCartesianDistance()
{
    CartesianPosition pos(3, 4, 0);
    QCOMPARE(pos.getDistance(), 5.0);
}

void PositionIntegrationTest::testCartesianVector()
{
    CartesianPosition pos(1, 2, 3);
    QVector3D vec = pos.toVector();

    QCOMPARE(vec.x(), 1.0f);
    QCOMPARE(vec.y(), 2.0f);
    QCOMPARE(vec.z(), 3.0f);
}

void PositionIntegrationTest::testEquatorialToVectorZero()
{
    EquatorialPosition pos(0, 0, 0);
    QVector3D vec = pos.toVector();

    QVERIFY(std::abs(vec.x()) < 1e-6);
    QVERIFY(std::abs(vec.y()) < 1e-6);
    QVERIFY(std::abs(vec.z()) < 1e-6);
}

void PositionIntegrationTest::testEquatorialToVectorSimple()
{
    EquatorialPosition pos(0, 0, 1);
    QVector3D vec = pos.toVector();

    QVERIFY(std::abs(vec.x() - 1.0f) < 1e-6);
    QVERIFY(std::abs(vec.y()) < 1e-6);
    QVERIFY(std::abs(vec.z()) < 1e-6);
}

void PositionIntegrationTest::testEquatorialPerfectCube()
{
    double ra = 45.0;
    double dec = 35.2643897;
    double distance = std::sqrt(3.0);

    EquatorialPosition pos(ra, dec, distance);
    QVector3D vec = pos.toVector();

    QVERIFY(std::abs(vec.x() - 1.0f) < 1e-4);
    QVERIFY(std::abs(vec.y() - 1.0f) < 1e-4);
    QVERIFY(std::abs(vec.z() - 1.0f) < 1e-4);
}

void PositionIntegrationTest::testEquatorialNorthPole()
{
    EquatorialPosition pos(123, 90, 5);
    QVector3D vec = pos.toVector();

    QVERIFY(std::abs(vec.x()) < 1e-5);
    QVERIFY(std::abs(vec.y()) < 1e-5);
    QVERIFY(std::abs(vec.z() - 5.0f) < 1e-5);
}

void PositionIntegrationTest::testEquatorialSouthPole()
{
    EquatorialPosition pos(50, -90, 5);
    QVector3D vec = pos.toVector();

    QVERIFY(std::abs(vec.x()) < 1e-5);
    QVERIFY(std::abs(vec.y()) < 1e-5);
    QVERIFY(std::abs(vec.z() + 5.0f) < 1e-5);
}

void PositionIntegrationTest::testEquatorialRAWrap()
{
    EquatorialPosition pos1(0, 0, 1);
    EquatorialPosition pos2(360, 0, 1);

    QVector3D v1 = pos1.toVector();
    QVector3D v2 = pos2.toVector();

    QVERIFY(std::abs(v1.x() - v2.x()) < 1e-6);
    QVERIFY(std::abs(v1.y() - v2.y()) < 1e-6);
    QVERIFY(std::abs(v1.z() - v2.z()) < 1e-6);
}

void PositionIntegrationTest::testEquatorialDistance()
{
    EquatorialPosition pos(10, 20, 42);
    QCOMPARE(pos.getDistance(), 42.0);
}

void PositionIntegrationTest::testDistanceInvariant()
{
    EquatorialPosition pos(123, 45, 10);
    QVector3D vec = pos.toVector();

    QVERIFY(std::abs(vec.length() - 10.0) < 1e-5);
}

void PositionIntegrationTest::testNegativeDistanceGeneral()
{
    EquatorialPosition pos(30, 45, -10);
    QVector3D vec = pos.toVector();

    QVERIFY(std::abs(vec.length() - 10.0) < 1e-5);
}


QTEST_MAIN(PositionIntegrationTest)
#include "positiontest.moc"
