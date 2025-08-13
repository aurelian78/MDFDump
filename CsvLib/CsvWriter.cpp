#include "CsvCore.h"
#include "CsvWriter.h"

CsvWriter::CsvWriter()
    : m_locale(QLocale::c())
{
}

CsvWriter::~CsvWriter()
{
    close();
}

QStringList CsvWriter::headers() const
{
    return m_headers;
}

bool CsvWriter::openFile(const QString& fileName, uint mode)
{
    QIODevice::OpenMode fileMode = QIODevice::WriteOnly | QIODevice::Text;
    if (mode & Append)
        fileMode |= QIODevice::ReadOnly;

    m_file.setFileName(fileName);
    if (!m_file.open(fileMode))
    {
        qWarning("CsvWriter::openFile: Failed to open '%s' for writing. %s",
                 qUtf8Printable(m_file.fileName()), qUtf8Printable(m_file.errorString()));
        return false;
    }

    m_stream.setDevice(&m_file);

    if (mode & Append)
    {
        m_headers = csvReadRecord(m_stream);
        m_stream.seek(m_file.size());
    }

    return true;
}

bool CsvWriter::openString(QString* string, uint mode)
{
    m_stream.setString(string);
    if (mode & Append)
        m_stream.seek(string->size());

    return true;
}

void CsvWriter::close()
{
    m_stream.flush();
    m_file.close();
}

CsvError CsvWriter::lastError() const
{
    return m_lastError;
}

bool CsvWriter::writeHeader(const QStringList& fields)
{
    int n = fields.count();
    if (n > 0)
    {
        m_stream << csvEscapeField(fields[0]);
        for (int i = 1; i < n; ++i)
            m_stream << ',' << csvEscapeField(fields[i]);
    }

    m_headers = fields;

    return (m_file.error() == QFileDevice::NoError);
}

bool CsvWriter::write(const QStringList& fields)
{
    int n = fields.count();
    if (n > 0)
    {
        m_stream << "\n" << csvEscapeField(fields[0]);
        for (int i = 1; i < n; ++i)
            m_stream << ',' << csvEscapeField(fields[i]);
    }

    return (m_file.error() == QFileDevice::NoError);
}

void CsvWriter::flush()
{
    m_stream.flush();
}

void CsvWriter::beginRow()
{
    m_fields.clear();
}

void CsvWriter::putInt(int field)
{
    m_fields.append(m_locale.toString(field));
}

void CsvWriter::putString(const QString& field)
{
    m_fields.append(field);
}

void CsvWriter::putStrings(const QStringList& fields)
{
    m_fields.append(fields);
}

void CsvWriter::endRow()
{
    write(m_fields);
}
