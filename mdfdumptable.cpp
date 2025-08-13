#include <QtCore/QDir>
#include <QtSql/QSqlDatabase>
#include <QtSql/QSqlError>
#include <QtSql/QSqlQuery>
#include <QtSql/QSqlRecord>

#include "csvwriter.h"
#include "mdfdumptable.h"

bool mdfDumpTable(const QString& tableName, const QDir& outDir, uint options)
{
    QSqlQuery query;
    query.setForwardOnly(true);

    if (options & MdfDump_IgnoreEmptyTables)
    {
        if (!query.exec(QString("SELECT COUNT(*) FROM %1").arg(tableName)))
        {
            qWarning("mdfDumpTable: Failed to execute query. %s",
                     qUtf8Printable(query.lastError().text()));
            return false;
        }

        if (query.next())
        {
            int count = query.value(0).toInt();
            if (count == 0)
                return true;
        }
    }

    const QString queryString = QString("SELECT * FROM %1").arg(tableName);

    if (!query.exec(queryString))
    {
        qWarning("mdfDumpTable: Failed to execute query. %s", qUtf8Printable(query.lastError().text()));
        return false;
    }

    QString fileName = tableName + ".csv";
    fileName.replace("[", QString());
    fileName.replace("]", QString());

    const QString filePath = outDir.absoluteFilePath(fileName);
    CsvWriter csv;
    if (!csv.openFile(filePath))
        return false;

    const QSqlRecord record = query.record();
    QStringList headers;
    const int n = record.count();
    for (int i = 0; i < n; ++i)
        headers.append(record.fieldName(i));
    csv.writeHeader(headers);

    while (query.next())
    {
        QStringList fields;
        for (int i = 0; i < n; ++i)
            fields.append(query.value(i).toString());

        csv.write(fields);
    }

    return true;
}

bool mdfDumpTable(const QString& schemaName, const QString& tableName, const QDir& outDir, uint options)
{
    return mdfDumpTable(QString("%1.%2").arg(schemaName, tableName), outDir, options);
}
