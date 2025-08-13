#ifndef CSVWRITER_H
#define CSVWRITER_H

#include <QtCore/QFile>
#include <QtCore/QLocale>
#include <QtCore/QStringList>
#include <QtCore/QTextStream>

#include "CsvCore.h"

/**
 * \brief The CsvWriter class provides a CSV (Comma Separated Values) writer.
 */
class CsvWriter
{
public:
    enum OpenMode
    {
        DefaultOpenMode = 0x0,
        Append = 0x1
    };

    CsvWriter();
    ~CsvWriter();

    QStringList headers() const;

    bool openFile(const QString& fileName, uint mode = DefaultOpenMode);
    bool openString(QString* string, uint mode = DefaultOpenMode);
    void close();
    CsvError lastError() const;

    bool writeHeader(const QStringList& fields);
    bool write(const QStringList& fields);
    void flush();

    void beginRow();
    void putBool(bool field);
    void putDateTime(const QDateTime& field);
    void putDouble(double field);
    void putInt(int field);
    void putString(const QString& field);
    void putStrings(const QStringList& fields);
    void endRow();

private:
    QLocale m_locale;
    QFile m_file;
    QTextStream m_stream;
    QStringList m_headers;
    QStringList m_fields;
    CsvError m_lastError;
};

#endif
