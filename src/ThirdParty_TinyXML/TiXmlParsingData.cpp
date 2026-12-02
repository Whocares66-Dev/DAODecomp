#include <string.h>
#include <stddef.h>
#include <ctype.h>
#include "TiXmlParsingData.h"
#include "TiXmlString.h"

class TiXmlDocument;
inline TiXmlString &TiXmlString::operator+=(const TiXmlString &suffix)
{
    return append(suffix.start(), suffix.size());
}

inline TiXmlString::~TiXmlString()
{
    if (rep_ != nullrep_)
        delete[] (int *)rep_;
}
namespace NXU
{
class TiXmlString;
class TiXmlBase
{
  public:
    static const char *ReadName(const char *, TiXmlString *, int);
    static bool StringEqual(const char *, const char *, bool, int);
};
} // namespace NXU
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
        location.row = location.col = -1;
    }
};
class TiXmlNode : public TiXmlBase
{
  public:
    TiXmlNode *parent;
    int unk14;
    TiXmlNode *firstChild;
    TiXmlNode *lastChild;
    TiXmlString value;
    TiXmlNode *prev;
    TiXmlNode *next;
    TiXmlDocument *GetDocument();
    void SetValue(const char *);
};
class TiXmlDocument : public TiXmlNode
{
  public:
    void SetError(int err, const char *loc, TiXmlParsingData *data, int enc);
    bool error;
    int errorId;
    TiXmlString str;
    int unk38;
    TiXmlCursor errorLocation;
};
class TiXmlUnknown : public TiXmlNode
{
  public:
    const char *Parse(const char *p, TiXmlParsingData *data, int encoding);
};
class TiXmlAttribute : public TiXmlBase
{
  public:
    TiXmlDocument *document;
    TiXmlString name;
    TiXmlString value;
    TiXmlAttribute *prev;
    TiXmlAttribute *next;
    TiXmlAttribute()
    {
        document = 0;
        prev = next = 0;
    }
    virtual ~TiXmlAttribute();
    virtual void Print();
    virtual const char *Parse(const char *, TiXmlParsingData *, int);
};
class TiXmlAttributeSet
{
  public:
    TiXmlAttribute sentinel;
    TiXmlAttribute *Find(const char *);
    void Add(TiXmlAttribute *);
};
class TiXmlElement : public TiXmlNode
{
  public:
    TiXmlAttributeSet attributeSet;
    const char *Parse(const char *, TiXmlParsingData *, int);
    const char *FUN_004B7B10(const char *, TiXmlParsingData *, int);
};
class TiXmlDeclaration : public TiXmlNode
{
  public:
    TiXmlString version;
    TiXmlString encoding;
    TiXmlString standalone;
    virtual const char *Parse(const char *, TiXmlParsingData *, int);
};
extern int DAT_00aeed98[];
extern const char *DAT_00BF45E0[];
extern char DAT_00ADFF52[];

// From src/ThirdParty_TinyXML/0x004B7160_TiXmlParsingData_Stamp.cpp
// FUNCTION: 0x004B7160
void TiXmlParsingData::Stamp(const char *now, int encoding)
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

// FUNCTION: 0x004B7410
void TiXmlDocument::SetError(int err, const char *loc, TiXmlParsingData *data, int enc)
{
    if (!error)
    {
        errorId = err;
        error = true;
        const char *description = DAT_00BF45E0[err];
        str.assign(description, strlen(description));
        errorLocation.col = -1;
        errorLocation.row = -1;
        if (loc && data)
        {
            data->Stamp(loc, enc);
            errorLocation = data->cursor;
        }
    }
}

// FUNCTION: 0x004B7480
const char *TiXmlUnknown::Parse(const char *p, TiXmlParsingData *data, int encoding)
{
    TiXmlDocument *doc = GetDocument();
    p = SkipWhiteSpace(p, encoding);
    if (data)
    {
        data->Stamp(p, encoding);
        location = data->cursor;
    }
    if (!p || !*p || *p != '<')
    {
        if (doc)
            doc->SetError(10, p, data, encoding);
        return 0;
    }
    p++;
    value.assign(DAT_00ADFF52, 0);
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

// FUNCTION: 0x004B80B0
const char *TiXmlElement::Parse(const char *p, TiXmlParsingData *data, int encoding)
{
    p = SkipWhiteSpace(p, encoding);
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
        location = data->cursor;
    }
    if (*p != '<')
    {
        if (document)
            document->SetError(4, p, data, encoding);
        return 0;
    }
    p = SkipWhiteSpace(p + 1, encoding);
    const char *pErr = p;
    p = NXU::TiXmlBase::ReadName(p, (NXU::TiXmlString *)&value, encoding);
    if (!p || !*p)
    {
        if (document)
            document->SetError(5, pErr, data, encoding);
        return 0;
    }
    TiXmlString endTag("</");
    endTag += value;
    endTag = ">";
    while (p && *p)
    {
        pErr = p;
        p = SkipWhiteSpace(p, encoding);
        if (!p || !*p)
        {
            if (document)
                document->SetError(7, pErr, data, encoding);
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
        else if (*p == '>')
        {
            ++p;
            p = FUN_004B7B10(p, data, encoding);
            if (!p || !*p)
            {
                if (document)
                    document->SetError(9, p, data, encoding);
                return 0;
            }
            if (NXU::TiXmlBase::StringEqual(p, endTag.start(), false, encoding))
            {
                p += endTag.size();
                return p;
            }
            else
            {
                if (document)
                    document->SetError(9, p, data, encoding);
                return 0;
            }
        }
        TiXmlAttribute *attrib = new TiXmlAttribute();
        if (!attrib)
        {
            if (document)
                document->SetError(3, pErr, data, encoding);
            return 0;
        }
        attrib->document = document;
        pErr = p;
        p = attrib->Parse(p, data, encoding);
        if (!p || !*p)
        {
            if (document)
                document->SetError(4, pErr, data, encoding);
            delete attrib;
            return 0;
        }
        TiXmlAttribute *node = attributeSet.Find(attrib->name.start());
        if (node)
        {
            ((TiXmlNode *)node)->SetValue(attrib->value.start());
            delete attrib;
            return 0;
        }
        attributeSet.Add(attrib);
    }
    return p;
}

// From src/ThirdParty_TinyXML/0x004B8760_TiXmlDeclaration_Parse.cpp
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
            const char *value = attrib.value.start();
            version.assign(value, strlen(value));
        }
        else if (NXU::TiXmlBase::StringEqual(p, "encoding", true, enc))
        {
            TiXmlAttribute attrib;
            p = attrib.Parse(p, data, enc);
            const char *value = attrib.value.start();
            encoding.assign(value, strlen(value));
        }
        else if (NXU::TiXmlBase::StringEqual(p, "standalone", true, enc))
        {
            TiXmlAttribute attrib;
            p = attrib.Parse(p, data, enc);
            const char *value = attrib.value.start();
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
