#include <QtCore/QCoreApplication>
#include <QtCore/QCommandLineParser>
#include <QtCore/QDir>
#include <QtCore/QJsonDocument>
#include <QtCore/QJsonObject>

#include <QtSql/QSqlDatabase>
#include <QtSql/QSqlError>
#include <QtSql/QSqlQuery>
#include <QtSql/QSqlRecord>

#include "mdfdumptable.h"

const QString DefaultsFileName = "mdfdump.defaults.json";

struct SqlTable
{
    QString tableName;
    QString schemaName;
};

struct Arguments
{
    Arguments()
        : ignoreEmptyTables(false)
    {}

    QString server;
    QString destination;
    QString database;
    bool ignoreEmptyTables;
};

/**
 * \brief Loads a query from the embedded resource.
 * \param fileName The name of the query to load.
 * \return The loaded query.
 */
QString loadQueryString(const QString& fileName)
{
    QString filePath = QString(":/queries/%1").arg(fileName);
    QFile file(filePath);
    if (!file.open(QFile::ReadOnly | QFile::Text))
    {
        qWarning("loadQueryString: Failed to load query file '%s'. %s",
                 qUtf8Printable(fileName),
                 qUtf8Printable(file.errorString()));
        return QString();
    }

    QTextStream stream(&file);
    return stream.readAll();
}

bool querySqlTables(QSqlDatabase db, QList<SqlTable*>* tables)
{
    QSqlQuery query(db);
    if (!query.exec(loadQueryString("select-tables.sql")))
    {
        qWarning("querySqlTables: Failed to execute query. %s",
                 qUtf8Printable(query.lastError().text()));
        return false;
    }

    while (query.next())
    {
        auto table = new SqlTable;
        table->tableName = query.value(QStringLiteral("table_name")).toString();
        table->schemaName = query.value(QStringLiteral("schema_name")).toString();

        tables->append(table);
    }

    return true;
}

bool writeEmptyArguments(const QDir& dir)
{
    if (!dir.exists(DefaultsFileName))
    {
        Arguments args;

        QJsonObject json;
        json.insert(QLatin1Literal("server"), QJsonValue(args.server));
        json.insert(QLatin1Literal("ignoreEmptyTables"), QJsonValue(args.ignoreEmptyTables));

        const QByteArray data = QJsonDocument(json).toJson();
        QFile file(dir.absoluteFilePath(DefaultsFileName));
        if (file.open(QFile::WriteOnly))
            file.write(data);
    }

    return true;
}

int main(int argc, char** argv)
{
    QCoreApplication application(argc, argv);

    QDir dir(QCoreApplication::applicationDirPath());
    writeEmptyArguments(dir);

    QCommandLineParser parser;
    parser.setApplicationDescription("Dumps the tables of the specified database as CSV files.");
    parser.addHelpOption();
    parser.addVersionOption();
    parser.addPositionalArgument("database", "The name of the database to dump.");
    QCommandLineOption serverOption("server", "The name of the SQL Server. Default is localhost.");
    serverOption.setValueName("name");
    parser.addOption(serverOption);
    QCommandLineOption destinationOption("destination", "The destination directory for the CSV files. Default is current directory.");
    destinationOption.setValueName("directory");
    parser.addOption(destinationOption);
    QCommandLineOption ignoreEmptyTablesOption("ignore-empty-tables", "If specified, empty tables will not be exported.");
    parser.addOption(ignoreEmptyTablesOption);
    parser.process(application);

    const QStringList positionalArguments = parser.positionalArguments();
    if (positionalArguments.isEmpty())
    {
        parser.showHelp(EXIT_FAILURE);
        return EXIT_FAILURE;
    }

    QString outDirName = QDir::currentPath();
    if (parser.isSet(destinationOption))
        outDirName = parser.value(destinationOption);
    const QDir outDir(outDirName);
    if (!outDir.exists() && outDir.isRelative())
        QDir::current().mkpath(outDirName);

    QString serverName = "localhost";
    if (parser.isSet(serverOption))
        serverName = parser.value(serverOption);

    uint options = MdfDump_NoOptions;
    if (parser.isSet(ignoreEmptyTablesOption))
        options |= MdfDump_IgnoreEmptyTables;

    QString databaseName = positionalArguments.at(0);
    QString connectionString = QString("Driver={SQL Server};Server=%1;Database=%2;Trusted_Connection=Yes;")
        .arg(serverName).arg(databaseName);

    QSqlDatabase database = QSqlDatabase::addDatabase("QODBC");
    if (!database.isValid())
    {
        return EXIT_FAILURE;
    }

    database.setDatabaseName(connectionString);
    if (!database.open())
    {
        qWarning("Failed to open database. %s", qUtf8Printable(database.lastError().text()));
        return EXIT_FAILURE;
    }

    QList<SqlTable*> tables;
    if (!querySqlTables(database, &tables))
        return EXIT_FAILURE;

    qInfo("The database contains %d tables", tables.count());
    for (const SqlTable* table : tables)
    {
        const QString tableName = QString("[%1].[%2]")
            .arg(table->schemaName)
            .arg(table->tableName);
        qInfo("Exporting table '%s'...", qUtf8Printable(tableName));
        mdfDumpTable(tableName, outDir, options);
    }

    return EXIT_SUCCESS;
}
