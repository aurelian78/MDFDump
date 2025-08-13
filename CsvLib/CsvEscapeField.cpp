#include <QtCore/QString>
#include "CsvCore.h"

/**
 * \brief Escapes the specified field if contains any of the following
 *        characters: COMMA, CR, LF or DQUOTE.
 * \param field The string to escape.
 * \return The escaped field.
 */
QString csvEscapeField(const QString& field)
{
    // escaped = DQUOTE *(TEXTDATA / COMMA / CR / LF / 2DQUOTE) DQUOTE

    if (field.isEmpty())
        return field;

    for (int i = 0, n = field.count(); i < n; ++i)
    {
        // We will stop as soon as we find any of the following
        // characters: COMMA, CR, LF or DQUOTE.
        switch (field[i].unicode())
        {
        case ',':
        case '\r':
        case '\n':
        case '\"':
        {
            QString s = field;
            s.replace('\"', "\"\"");
            return "\"" + s + "\"";
        }
        }
    }

    return field;
}

/**
 * \brief Escapes the specified field if contains any of the following
 *        characters: CR, LF, CsvFormat.quoteChar or CsvFormat.delimiter.
 * \param field The string to escape.
 * \param format The CSV formatting information.
 * \return The escaped field.
 */
QString csvEscapeField(const QString& field, const CsvFormat& format)
{
    if (field.isEmpty())
        return field;

    int n = field.size();
    for (int i = 0; i < n; ++i)
    {
        const QChar ch = field[i];
        if (ch == '\r' || ch == '\n' || ch == format.delimiter || ch == format.quoteChar)
        {
            QString s = field;
            s.replace(QString(format.quoteChar), QString(2, format.quoteChar));
            return QString(format.quoteChar) + s + QString(format.quoteChar);
        }
    }

    return field;
}
