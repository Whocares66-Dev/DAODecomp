#include "NXU/TiXmlString.h"
#include "NXU/TiXmlParsingData.h"
class TiXmlBase
{
  public:
    static const char *SkipWhiteSpace(const char *, int);
    static bool IsWhiteSpace(unsigned char);
};
namespace NXU
{
class TiXmlDocument
{
  public:
    void SetError(int, const char *, TiXmlParsingData *, int);
};
class TiXmlBase
{
  public:
    virtual ~TiXmlBase();
    int row, col, unkC;
    TiXmlDocument *document;
    static const char *ReadName(const char *, TiXmlString *, int);
    static const char *ReadText(const char *, TiXmlString *, bool, const char *, bool, int);
};
class TiXmlAttribute : public TiXmlBase
{
  public:
    TiXmlString name, value;
    const char *Parse(const char *, TiXmlParsingData *, int);
};
} // namespace NXU
// FUNCTION: 0x008DF660
const char *NXU::TiXmlAttribute::Parse(const char *p, TiXmlParsingData *data, int encoding)
{
    p = ::TiXmlBase::SkipWhiteSpace(p, encoding);
    if (!p || !*p)
        return 0;
    if (data)
    {
        data->Stamp(p, encoding);
        row = data->cursor.row;
        col = data->cursor.col;
    }
    const char *q = TiXmlBase::ReadName(p, &name, encoding);
    if (!q || !*q)
    {
        if (document)
            document->SetError(7, p, data, encoding);
        return 0;
    }
    q = ::TiXmlBase::SkipWhiteSpace(q, encoding);
    if (!q || !*q || *q != '=')
    {
        if (document)
            document->SetError(7, q, data, encoding);
        return 0;
    }
    p = ::TiXmlBase::SkipWhiteSpace(q + 1, encoding);
    if (!p || !*p)
    {
        if (document)
            document->SetError(7, p, data, encoding);
        return 0;
    }
    if (*p == '\'')
        p = TiXmlBase::ReadText(p + 1, &value, false, "'", false, encoding);
    else if (*p == '"')
        p = TiXmlBase::ReadText(p + 1, &value, false, "\"", false, encoding);
    else
    {
        value = "";
        while (p && *p && !::TiXmlBase::IsWhiteSpace((unsigned char)*p) && *p != '\n' && *p != '\r' && *p != '/' &&
               *p != '>')
        {
            char c = *p;
            value.append(&c, 1);
            ++p;
        }
    }
    return p;
}
