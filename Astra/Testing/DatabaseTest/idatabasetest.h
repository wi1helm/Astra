#ifndef IDATABASETEST_H
#define IDATABASETEST_H

#include <QTest>
#include "data/database/idatabase.h"

class IDatabaseTest : public QObject
{
    Q_OBJECT

protected:
    IDataBase* db = nullptr;
    virtual IDataBase* createDatabase() = 0;

private slots:
    void initTestCase() {
        db = createDatabase();
        QVERIFY2(db->open(":memory:"), "Failed to open database");
        bool ok = db->execute(
            "CREATE TABLE IF NOT EXISTS TestTable ("
            "ID INTEGER PRIMARY KEY, "
            "Name TEXT NOT NULL)"
            );
        QVERIFY2(ok, "Failed to create test table");
    }

    void cleanupTestCase() {
        db->execute("DROP TABLE IF EXISTS TestTable");
        db->close();
        delete db;
    }

    void cleanup() {
        db->execute("DELETE FROM TestTable");
    }

    void testIsOpen() {
        QVERIFY2(db->isOpen(), "Database should be open");
    }

    void testExecuteValidQuery() {
        bool ok = db->execute("SELECT * FROM TestTable");
        QVERIFY2(ok, "Valid query should execute successfully");
    }

    void testExecuteInvalidQuery() {
        bool ok = db->execute("THIS IS NOT SQL");
        QVERIFY2(!ok, "Invalid query should return false");
    }

    void testInsertRow() {
        QVariantMap row;
        row["Name"] = "Sirius";
        bool ok = db->insertRow("TestTable", row);
        QVERIFY2(ok, "insertRow() failed");
    }

    void testInsertRowEmptyMap() {
        bool ok = db->insertRow("TestTable", QVariantMap{});
        QVERIFY2(!ok, "insertRow() should fail with empty map");
    }

    void testGetTable() {
        QVariantMap row;
        row["Name"] = "Sirius";
        db->insertRow("TestTable", row);

        auto result = db->getTable("TestTable", {"ID", "Name"});
        QVERIFY2(!result.isEmpty(), "getTable() returned empty result");

        bool found = false;
        for (const auto& r : result)
            if (r[1] == "Sirius") { found = true; break; }
        QVERIFY2(found, "Inserted row not found in getTable()");
    }

    void testGetTableEmpty() {
        auto result = db->getTable("TestTable", {"ID", "Name"});
        QVERIFY2(result.isEmpty(), "getTable() should return empty for empty table");
    }

    void testGetTableSize() {
        QVariantMap row;
        row["Name"] = "Sirius";
        db->insertRow("TestTable", row);

        auto size = db->getTableSize("TestTable");
        QVERIFY2(size == 1, "getTableSize() returned wrong size");
    }

    void testGetTableSizeEmpty() {
        auto size = db->getTableSize("TestTable");
        QVERIFY2(size == 0, "getTableSize() should return 0 for empty table");
    }

    void testGetTableSizeNonExistent() {
        auto size = db->getTableSize("DoesNotExist");
        QVERIFY2(size == 0, "getTableSize() should return 0 for missing table");
    }

    void testSearchTable() {
        QVariantMap row;
        row["Name"] = "Sirius";
        db->insertRow("TestTable", row);

        auto result = db->searchTable("TestTable", {"ID", "Name"}, "WHERE Name = 'Sirius'");
        QVERIFY2(!result.isEmpty(), "searchTable() found nothing");
        QVERIFY2(result[0][1] == "Sirius", "searchTable() returned wrong row");
    }

    void testSearchTableNoMatch() {
        auto result = db->searchTable("TestTable", {"ID", "Name"}, "WHERE Name = 'DoesNotExist'");
        QVERIFY2(result.isEmpty(), "searchTable() should return empty for no match");
    }

    void testGetDuplicatesNone() {
        QVariantMap row;
        row["Name"] = "Sirius";
        db->insertRow("TestTable", row);

        auto result = db->getDuplicates("TestTable", {"ID", "Name"}, "Name", "'Sirius'");
        QVERIFY2(result.isEmpty() || result[0].isEmpty(), "Expected no duplicates for unique entry");
    }

    void testGetDuplicatesFound() {
        QVariantMap row;
        row["Name"] = "Vega";
        db->insertRow("TestTable", row);
        db->insertRow("TestTable", row);

        auto result = db->getDuplicates("TestTable", {"ID", "Name"}, "Name", "'Vega'");
        QVERIFY2(result.size() >= 2, "Expected at least 2 duplicate rows for Vega");
    }
};

#endif // IDATABASETEST_H
