#include <ctype.h>
#include <string.h>
#include "NXU/TiXmlString.h"
#include "NXU/TiXmlParsingData.h"

#include "NXU/TiXmlAttributeSet.h"

class TiXmlAttribute;
class TiXmlAttributeSet
{
  public:
    void Add(TiXmlAttribute *);
};
namespace NXU
{
inline TiXmlBase::TiXmlBase()
{
    col = -1;
    row = -1;
    userData = 0;
}
inline TiXmlAttribute::TiXmlAttribute()
{
    document = 0;
    next = 0;
    prev = 0;
}
class TiXmlNode : public TiXmlBase
{
  public:
    TiXmlDocument *GetDocument();
    void SetValue(const char *);
    char pad10[16];
    TiXmlString value;
    char pad24[8];
};
class TiXmlDocument : public TiXmlNode
{
  public:
    void SetError(int err, const char *loc, TiXmlParsingData *data, int enc);
    bool error;
    int errorId;
    TiXmlString errorDesc;
    int unk38;
    TiXmlCursor errorLocation;
};
class TiXmlUnknown : public TiXmlNode
{
  public:
    const char *Parse(const char *p, TiXmlParsingData *data, TiXmlEncoding encoding);
};
TiXmlString operator+(const char *, const TiXmlString &);
TiXmlString operator+(const TiXmlString &, const char *);
class TiXmlElement : public TiXmlNode
{
  public:
    TiXmlAttributeSet attributeSet;
    const char *Parse(const char *, TiXmlParsingData *, TiXmlEncoding);

  protected:
    const char *ReadValue(const char *, TiXmlParsingData *, TiXmlEncoding);
};
class TiXmlDeclaration : public TiXmlNode
{
  public:
    TiXmlString version;
    TiXmlString encoding;
    TiXmlString standalone;
    const char *Parse(const char *, TiXmlParsingData *, TiXmlEncoding);
};
} // namespace NXU
__forceinline void AssignString(NXU::TiXmlString &a, const NXU::TiXmlString &b)
{
    a.assign(b.data(), b.length());
}
extern const int DAT_00B39A68[];
extern const char *DAT_00c14f60[];

namespace NXU
{
// FUNCTION: 0x008DE2C0
void TiXmlParsingData::Stamp(const char *now, int encoding)
{
    if (tabsize >= 1)
    {
        int row = cursor.row;
        int col = cursor.col;
        const unsigned char *p = (const unsigned char *)stamp;
        const unsigned char *end = (const unsigned char *)now;
        while (p < end)
        {
            switch (*p)
            {
            case 0:
                goto done;
            case 13:
                row++;
                col = 0;
                p++;
                if (*p == 10)
                    p++;
                break;
            case 10:
                row++;
                col = 0;
                p++;
                if (*p == 13)
                    p++;
                break;
            case 9:
                p++;
                col = (col / tabsize + 1) * tabsize;
                break;
            case 0xef:
                if (encoding != 1)
                {
                    p++;
                    col++;
                    break;
                }
                if (p[1] != 0 && p[2] != 0)
                {
                    if (p[1] == 0xbb && p[2] == 0xbf)
                    {
                        p += 3;
                    }
                    else if (p[1] == 0xbf && p[2] == 0xbe)
                    {
                        p += 3;
                    }
                    else if (p[1] == 0xbf && p[2] == 0xbf)
                    {
                        p += 3;
                    }
                    else
                    {
                        p += 3;
                        col++;
                    }
                }
                break;
            default:
                if (encoding == 1)
                {
                    int n = DAT_00B39A68[*p];
                    if (n == 0)
                        n = 1;
                    p += n;
                }
                else
                {
                    p++;
                }
                col++;
                break;
            }
        }
        cursor.row = row;
        cursor.col = col;
        stamp = (const char *)p;
    }
done:
    return;
}

// FUNCTION: 0x008DE6E0
void TiXmlDocument::SetError(int err, const char *loc, TiXmlParsingData *data, int enc)
{
    if (!error)
    {
        errorId = err;
        error = true;
        const char *description = DAT_00c14f60[err];
        errorDesc.assign(description, strlen(description));
        errorLocation.col = -1;
        errorLocation.row = -1;
        if (loc && data)
        {
            data->Stamp(loc, enc);
            errorLocation = data->cursor;
        }
    }
}

// FUNCTION: 0x008DE750
const char *TiXmlUnknown::Parse(const char *p, TiXmlParsingData *data, TiXmlEncoding encoding)
{
    TiXmlDocument *doc = GetDocument();
    p = TiXmlBase::SkipWhiteSpace(p, encoding);
    if (data)
    {
        data->Stamp(p, encoding);
        row = data->cursor.row;
        col = data->cursor.col;
    }
    if (!p || !*p || *p != '<')
    {
        if (doc)
            doc->SetError(10, p, data, encoding);
        return 0;
    }
    p++;
    value.assign("", 0);
    while (p)
    {
        if (*p == 0)
            goto e4;
        if (*p == '>')
            goto e5;
        char c = *p;
        value.append(&c, 1);
        p++;
    }
    if (doc)
        doc->SetError(10, 0, 0, encoding);
e4:
    if (*p == '>')
        return p + 1;
    return p;
e5:
    return p + 1;
}

} // namespace NXU

// FUNCTION: 0x008DF220
const char *NXU::TiXmlElement::Parse(const char *p, TiXmlParsingData *data, TiXmlEncoding encoding)
{
    p = TiXmlBase::SkipWhiteSpace(p, encoding);
    TiXmlDocument *document = GetDocument();
    if (!p || !*p)
    {
        if (document)
            document->SetError(4, 0, 0, encoding);
        return 0;
    }
    if (data)
    {
        data->Stamp(p, encoding);
        row = data->cursor.row;
        col = data->cursor.col;
    }
    if (*p != '<')
    {
        if (document)
            document->SetError(4, p, data, encoding);
        return 0;
    }
    p = TiXmlBase::SkipWhiteSpace(p + 1, encoding);
    const char *pErr;
    pErr = p;
    p = TiXmlBase::ReadName(p, &value, encoding);
    if (!p || !*p)
    {
        if (document)
            document->SetError(5, pErr, data, encoding);
        return 0;
    }
    static TiXmlString endTag;
    AssignString(endTag, "</" + value + ">");
    while (p && *p)
    {
        const char *pWithWhiteSpace = p;
        p = TiXmlBase::SkipWhiteSpace(p, encoding);
        if (!p || !*p)
        {
            if (document)
                document->SetError(7, pWithWhiteSpace, data, encoding);
            return 0;
        }
        if (*p == '/')
        {
            ++p;
            if (*p != '>')
            {
                if (document)
                    document->SetError(8, p, data, encoding);
                return 0;
            }
            return p + 1;
        }
        if (*p == '>')
        {
            p = ReadValue(p + 1, data, encoding);
            if (!p || !*p)
                return 0;
            if (TiXmlBase::StringEqual(p, endTag.data(), false, encoding))
                return p + endTag.length();
            if (document)
                document->SetError(9, p, data, encoding);
            return 0;
        }
        TiXmlAttribute *attrib = new TiXmlAttribute();
        if (!attrib)
        {
            if (document)
                document->SetError(3, pWithWhiteSpace, data, encoding);
            return 0;
        }
        attrib->document = document;
        const char *pAttribute = p;
        p = attrib->Parse(p, data, encoding);
        if (!p || !*p)
        {
            if (document)
                document->SetError(4, pAttribute, data, encoding);
            delete attrib;
            return 0;
        }
        TiXmlAttribute *node = attributeSet.Find(attrib->name);
        if (!node)
            reinterpret_cast< ::TiXmlAttributeSet *>(&attributeSet)->Add(reinterpret_cast< ::TiXmlAttribute *>(attrib));
        else
        {
            node->SetValue(attrib->value.data());
            delete attrib;
            return 0;
        }
    }
    return p;
}

static __forceinline bool IsWhiteSpaceChar(char c)
{
    return isspace((unsigned char)c) || c == '\n' || c == '\r';
}

// FUNCTION: 0x008DF990
const char *NXU::TiXmlDeclaration::Parse(const char *p, TiXmlParsingData *data, TiXmlEncoding enc)
{
    p = TiXmlBase::SkipWhiteSpace(p, enc);
    TiXmlDocument *document = GetDocument();
    if (!p || !*p || !TiXmlBase::StringEqual(p, "<?xml", true, enc))
    {
        if (document)
            document->SetError(12, 0, 0, enc);
        return 0;
    }
    if (data)
    {
        data->Stamp(p, enc);
        row = data->cursor.row;
        col = data->cursor.col;
    }
    p += 5;
    version.assign("", 0);
    encoding.assign("", 0);
    standalone.assign("", 0);
    while (p && *p)
    {
        if (*p == '>')
            return p + 1;
        p = TiXmlBase::SkipWhiteSpace(p, enc);
        if (TiXmlBase::StringEqual(p, "version", true, enc))
        {
            TiXmlAttribute attrib;
            p = attrib.Parse(p, data, enc);
            const char *v = attrib.value.data();
            version.assign(v, strlen(v));
        }
        else if (TiXmlBase::StringEqual(p, "encoding", true, enc))
        {
            TiXmlAttribute attrib;
            p = attrib.Parse(p, data, enc);
            const char *v = attrib.value.data();
            encoding.assign(v, strlen(v));
        }
        else if (TiXmlBase::StringEqual(p, "standalone", true, enc))
        {
            TiXmlAttribute attrib;
            p = attrib.Parse(p, data, enc);
            const char *v = attrib.value.data();
            standalone.assign(v, strlen(v));
        }
        else
        {
            while (p && *p && *p != '>' && !IsWhiteSpaceChar(*p))
                ++p;
        }
    }
    return 0;
}
