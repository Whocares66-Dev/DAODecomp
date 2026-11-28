#include <string.h>
#include <ctype.h>
#include "TiXmlString.h"
#include "TiXmlParsingData.h"
extern int DAT_00aeed98[];

// From src/ThirdParty_TinyXML/0x004B7160_TiXmlParsingData_Stamp.cpp

__declspec(noinline) inline void TiXmlParsingData::Stamp(const char *now, int encoding)
{
    if (tabsize < 1)
        return;

    int row = cursor.row;
    int col = cursor.col;
    const char *p = stamp;

    while (p < now)
    {
        const unsigned char *pU = (const unsigned char *)p;
        switch (*pU)
        {
        case 0:
            return;
        case 13:
            ++row;
            col = 0;
            ++p;
            if (*p == 10)
                ++p;
            break;
        case 10:
            ++row;
            col = 0;
            ++p;
            if (*p == 13)
                ++p;
            break;
        case 9:
            ++p;
            col = (col / tabsize + 1) * tabsize;
            break;
        case 0xef:
            if (encoding == 1)
            {
                if (*(p + 1) && *(p + 2))
                {
                    if (*(pU + 1) == 0xbb && *(pU + 2) == 0xbf)
                        p += 3;
                    else if (*(pU + 1) == 0xbf && *(pU + 2) == 0xbe)
                        p += 3;
                    else if (*(pU + 1) == 0xbf && *(pU + 2) == 0xbf)
                        p += 3;
                    else
                    {
                        p += 3;
                        ++col;
                    }
                }
            }
            else
            {
                ++p;
                ++col;
            }
            break;
        default:
            if (encoding == 1)
            {
                int step = DAT_00aeed98[*pU];
                if (step == 0)
                    step = 1;
                p += step;
                ++col;
            }
            else
            {
                ++p;
                ++col;
            }
            break;
        }
    }
    cursor.row = row;
    cursor.col = col;
    stamp = p;
}

class TiXmlDocument
{
  public:
    void SetError(int, const char *, TiXmlParsingData *, int);
};
class TiXmlBase
{
  public:
    virtual ~TiXmlBase();
    virtual void Print() = 0;
    virtual const char *Parse(const char *, TiXmlParsingData *, int) = 0;
    static const char *SkipWhiteSpace(const char *, int);
    TiXmlCursor location;
    void *userData;
    TiXmlBase() : userData(0)
    {
        location.col = -1;
        location.row = -1;
    }
};
namespace NXU
{
class TiXmlBase
{
  public:
    static bool StringEqual(const char *, const char *, bool, int);
};
} // namespace NXU
class TiXmlNode : public TiXmlBase
{
  public:
    int pad[7];
    TiXmlDocument *GetDocument();
};
class TiXmlAttribute : public TiXmlBase
{
  public:
    void *document;
    char *name;
    char *value;
    TiXmlAttribute *prev;
    TiXmlAttribute *next;
    TiXmlAttribute()
    {
        name = TiXmlString::nullrep_;
        value = TiXmlString::nullrep_;
        document = 0;
        next = 0;
        prev = 0;
    }
    virtual void Print();
    virtual const char *Parse(const char *, TiXmlParsingData *, int);
    const char *Value() const
    {
        return value + 8;
    }
};
class TiXmlDeclaration : public TiXmlNode
{
  public:
    TiXmlString version, encoding, standalone;
    virtual const char *Parse(const char *, TiXmlParsingData *, int);
};
// FUNCTION: 0x004B8760
const char *TiXmlDeclaration::Parse(const char *p, TiXmlParsingData *data, int enc)
{
    p = SkipWhiteSpace(p, enc);
    TiXmlDocument *document = GetDocument();
    if (!p || !*p || !NXU::TiXmlBase::StringEqual(p, "<?xml", true, enc))
    {
        if (document)
            document->SetError(12, 0, 0, enc);
        return 0;
    }
    if (data)
    {
        data->Stamp(p, enc);
        location = data->cursor;
    }
    p += 5;
    version.assign("", 0);
    encoding.assign("", 0);
    standalone.assign("", 0);
    while (p && *p)
    {
        if (*p == '>')
            return p + 1;
        p = SkipWhiteSpace(p, enc);
        if (NXU::TiXmlBase::StringEqual(p, "version", true, enc))
        {
            TiXmlAttribute attrib;
            p = attrib.Parse(p, data, enc);
            const char *value = attrib.Value();
            version.assign(value, strlen(value));
        }
        else if (NXU::TiXmlBase::StringEqual(p, "encoding", true, enc))
        {
            TiXmlAttribute attrib;
            p = attrib.Parse(p, data, enc);
            const char *value = attrib.Value();
            encoding.assign(value, strlen(value));
        }
        else if (NXU::TiXmlBase::StringEqual(p, "standalone", true, enc))
        {
            TiXmlAttribute attrib;
            p = attrib.Parse(p, data, enc);
            const char *value = attrib.Value();
            standalone.assign(value, strlen(value));
        }
        else
        {
            while (p)
            {
                unsigned char c = *p;
                if (!c || c == '>' || isspace(c) || c == '\n' || c == '\r')
                    break;
                ++p;
            }
        }
    }
    return 0;
}
