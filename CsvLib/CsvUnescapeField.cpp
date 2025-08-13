#include "CsvCore.h"

/**
 * \brief Unescapes the specified field by removing the DQUOTE character from the
 *  beginning and from the end of the field. Each double occurrence of the
 *  DQUOTE character inside the field is replaced with one DQUOTE character.
 * \param[in] field The field to unescape.
 * \return The unescaped field. If the field does not begin and end with the DQUOTE
 *  character, then the field is returned unchanged.
 */
QString csvUnescapeField(const QString& field)
{
    if (field.isEmpty())
        return field;

    if (field.startsWith('\"') && field.endsWith('\"'))
    {
        QString s = field.mid(1, field.count() - 2);
        s.replace("\"\"", "\"");
        return s;
    }
    else
    {
        return field;
    }
}

QString csvUnescapeField(const QString& field, const CsvFormat& format)
{
    if (field.isEmpty())
        return field;

    if (field.startsWith(format.quoteChar) && field.endsWith(format.quoteChar))
    {
        QString s = field.mid(1, field.count() - 2);
        s.replace(QString(2, format.quoteChar), QString(format.quoteChar));
        return s;
    }
    else
    {
        return field;
    }
}
