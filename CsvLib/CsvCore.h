#ifndef CSVCORE_H
#define CSVCORE_H

#include <QtCore/QCoreApplication>
class QTextStream;

class CsvError
{
    Q_DECLARE_TR_FUNCTIONS(CsvError)

public:
    enum Type
    {
        NoError = 0,
        ColumnNotFoundError,
        OpenFileError,
        /** Represents a file remove error, requires 1 argument (fileName). */
        FileRemoveError,
        /** Represents a file rename error, requires 2 arguments (oldName, newName). */
        FileRenameError
    };

public:
    CsvError()
        : type(NoError)
    {}

    QString text;
    Type type;

    void set(Type type);

    static QString displayText(Type type);
    static QString displayText(Type type, const QString& a1);
    static QString displayText(Type type, const QString& a1, const QString& a2);
};

struct CsvFormat
{
    CsvFormat()
        : delimiter(',')
        , quoteChar('\"')
    {}

    QChar delimiter;
    QChar quoteChar;
};

QString csvEscapeField(const QString& field);
QString csvEscapeField(const QString& field, const CsvFormat& format);

QString csvUnescapeField(const QString& field);
QString csvUnescapeField(const QString& field, const CsvFormat& format);

QStringList csvReadRecord(QTextStream& stream, uint* lineCounter = nullptr);

#endif
