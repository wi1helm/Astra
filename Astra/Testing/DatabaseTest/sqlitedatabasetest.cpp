#include "idatabasetest.h"
#include "data/database/sqlitedatabase.h"

class SQLiteDatabaseTest : public IDatabaseTest
{
    Q_OBJECT

protected:
    IDataBase* createDatabase() override {
        return new SQLiteDataBase();
    }
};

QTEST_MAIN(SQLiteDatabaseTest)
#include "sqlitedatabasetest.moc"
