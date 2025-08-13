#include "CsvCore.h"
#include <QtCore/QTextStream>

/**
 * @brief Reads an non-escaped CSV field, and stops when the COMMA, LF or the
 *        end of the string is reached.
 * @param[in] string The string to read from.
 * @param[in,out] pos The position in string where to start the reading, on return will contain
 *  the position of the next field (if any).
 */
static QString csvReadField(const QString& string, int* pos)
{
    Q_ASSERT(pos);

    int i = *pos;
    for (; i < string.length(); ++i)
    {
        if (string.at(i) == ',' || string.at(i) == '\n')
            break;
    }

    QString result = string.mid(*pos, i - *pos);
    *pos = i;
    return result;
}

static QString csvReadQuotedField(QTextStream& stream, QString& line, int* pos)
{
    Q_ASSERT(pos);
    Q_ASSERT(line.at(*pos) == '\"');

    QString result;

    // escaped = DQUOTE *(TEXTDATA / COMMA / CR / LF / 2DQUOTE) DQUOTE
    (*pos)++;
    int i = *pos;

    for (;;)
    {
        bool endOfField = false;

        for (int n = line.length(); i < n; ++i)
        {
            const QChar ch = line.at(i);

            if (ch == '\"')
            {
                if (i + 1 < n && line.at(i + 1) == '\"')
                {
                    // We found a 2DQUOTE
                    result += '\"';
                    ++i;
                    continue;
                }
                else
                {
                    // End of quoted field.
                    ++i;
                    endOfField = true;
                    break;
                }
            }
            else
                result += ch;
        }

        if (endOfField)
            break;

        if (stream.atEnd())
            break;

        line = stream.readLine();
        *pos = 0;
        i = 0;
        result += '\n';
    }

    *pos = i;

    return result;
}

/**
 * @brief Reads a CSV record from the specified stream.
 * @param[in] stream The text stream to read from.
 * @param[out] lineCounter Optional. The line counter will be incremented for each new line.
 * @return A list of strings, one for each field.
 */
QStringList csvReadRecord(QTextStream& stream, uint* lineCounter)
{
    static uint tmpLineCounter = 1;
    if (!lineCounter)
        lineCounter = &tmpLineCounter;

    QStringList fields;
    static QString field;
    QChar ch;

    enum State
    {
        StartField,
        QuotedField,
        EndRecord
    }
    state = StartField;

    // record = field *(COMMA field)
    // field = (escaped / non-escaped)
    // escaped = DQUOTE *(TEXTDATA / COMMA / CR / LF / 2DQUOTE) DQUOTE
    // non-escaped = *TEXTDATA

    field.clear();
    field.reserve(31);

    while (!stream.atEnd() && (state != EndRecord))
    {
        QString line = stream.readLine();
        if (line.isEmpty())
            break;
        line += '\n';

        for (int i = 0, n = line.length(); i < n; ++i)
        {
            ch = line.at(i);

            switch (ch.toLatin1())
            {
            case '\"':
                if (state == QuotedField)
                {
                    field += ch;
                }
                else
                {
                    // Start an escaped field.
                    state = QuotedField;
                    field += ch;
                }
                break;

            case '\n':
            case ',':
                if (state == QuotedField && (field.count('\"') % 2) == 1)
                {
                    // We still are in a quoted field if the number of quotes is odd.
                    field += ch;
                }
                else
                {
                    fields += csvUnescapeField(field);
                    field.clear();
                    field.reserve(31);
                    state = (ch == '\n') ? EndRecord : StartField;
                }
                *lineCounter += (ch == '\n') ? 1: 0;
                break;

            default:
                field += ch;
                break;
            }
        }
    }

    if (state != EndRecord)
        fields += csvUnescapeField(field);

    return fields;
}

#if 0
void csvReadRecord(QTextStream& stream, QVector<CsvFieldInfo>& fieldInfos, uint* lineCounter)
{
    static uint tempLineCounter = 1;
    if (!lineCounter)
        lineCounter = &tempLineCounter;

    QChar ch;

    // record = field *(COMMA field)
    // field = (escaped / non-escaped)
    // escaped = DQUOTE *(TEXTDATA / COMMA / CR / LF / 2DQUOTE) DQUOTE
    // non-escaped = *TEXTDATA

    while (!stream.atEnd())
    {
        QString line = stream.readLine();
        if (line.isEmpty())
            break;

        int fieldIndex = 0;
        for (int i = 0, n = line.length(); i < n; ++i)
        {
            ch = line.at(i);

            if (ch == '\"')
            {
                fields += csvReadQuotedField(stream, line, &i);
                n = line.length();
            }
            else
                csvReadField(line, &fieldInfos[fieldIndex], &i);

            if (i == n)
                break;
        }

        break;
    }
}
#endif

QStringList csvReadRecord2(QTextStream& stream, uint* lineCounter, int fieldCountHint)
{
    static uint tempLineCounter = 1;
    if (!lineCounter)
        lineCounter = &tempLineCounter;

    QStringList fields;
    QChar ch;

    if (fieldCountHint > 0)
        fields.reserve(fieldCountHint);

    // record = field *(COMMA field)
    // field = (escaped / non-escaped)
    // escaped = DQUOTE *(TEXTDATA / COMMA / CR / LF / 2DQUOTE) DQUOTE
    // non-escaped = *TEXTDATA

    while (!stream.atEnd())
    {
        (*lineCounter)++;
        QString line = stream.readLine();
        if (line.isEmpty())
            break;

        for (int i = 0, n = line.length(); i < n; ++i)
        {
            ch = line.at(i);

            if (ch == '\"')
            {
                fields += csvReadQuotedField(stream, line, &i);
                n = line.length();
            }
            else
                fields += csvReadField(line, &i);

            if (i == n)
                break;
        }

        if (line.endsWith(','))
            fields += QString();

        break;
    }

    return fields;
}

void csvReadRecordInto(QTextStream& stream, QStringList* fields, uint* lineCounter)
{
    Q_ASSERT(fields);

    static uint tempLineCounter = 1;
    static QString line;

    fields->clear();
    if (!lineCounter)
        lineCounter = &tempLineCounter;

    QChar ch;

    // record = field *(COMMA field)
    // field = (escaped / non-escaped)
    // escaped = DQUOTE *(TEXTDATA / COMMA / CR / LF / 2DQUOTE) DQUOTE
    // non-escaped = *TEXTDATA

    while (!stream.atEnd())
    {
        (*lineCounter)++;
        stream.readLineInto(&line);
        if (line.isEmpty())
            break;

        for (int i = 0, n = line.length(); i < n; ++i)
        {
            ch = line.at(i);

            if (ch == '\"')
            {
                fields->append(csvReadQuotedField(stream, line, &i));
                n = line.length();
            }
            else
                fields->append(csvReadField(line, &i));

            if (i == n)
                break;
        }

        if (line.endsWith(','))
            fields->append(QString());

        break;
    }
}
