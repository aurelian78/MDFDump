#ifndef MDFDUMPTABLE_H
#define MDFDUMPTABLE_H

class QDir;
class QString;

/**
 * @brief Specifies the options for dumping a table.
 */
enum MdfDumpOptions
{
    MdfDump_NoOptions = 0x0,
    MdfDump_IgnoreEmptyTables = 0x1
};

bool mdfDumpTable(const QString& tableName, const QDir& outDir, uint options = MdfDump_NoOptions);
bool mdfDumpTable(const QString& schemaName, const QString& tableName, const QDir& outDir, uint options = MdfDump_NoOptions);

#endif
